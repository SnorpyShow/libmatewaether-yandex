#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <time.h>
#include <json-glib/json-glib.h>

#define MATEWEATHER_I_KNOW_THIS_IS_UNSTABLE
#include "weather.h"
#include "weather-priv.h"

#define YANDEX_API_URL "https://api.weather.yandex.ru/graphql/query"

typedef struct {
    WeatherInfo *info;
    SoupMessage *message;
} YandexRequest;

static JsonObject *
get_object(JsonObject *obj, const gchar *name)
{
    if (!obj || !json_object_has_member(obj, name))
        return NULL;

    JsonNode *node = json_object_get_member(obj, name);

    if (!JSON_NODE_HOLDS_OBJECT(node))
        return NULL;

    return json_node_get_object(node);
}

static gdouble
get_number(JsonObject *obj, const gchar *name)
{
    if (!obj || !json_object_has_member(obj, name))
        return 0.0;

    return json_object_get_double_member(obj, name);
}

static const gchar *
get_string(JsonObject *obj, const gchar *name)
{
    if (!obj || !json_object_has_member(obj, name))
        return NULL;

    return json_object_get_string_member(obj, name);
}

static WeatherWindDirection
wind_direction(gdouble degrees)
{
    static const WeatherWindDirection directions[] = {
        WIND_N, WIND_NNE, WIND_NE, WIND_ENE,
        WIND_E, WIND_ESE, WIND_SE, WIND_SSE,
        WIND_S, WIND_SSW, WIND_SW, WIND_WSW,
        WIND_W, WIND_WNW, WIND_NW, WIND_NNW
    };

    gint sector = ((gint)((degrees + 11.25) / 22.5)) % 16;
    return directions[sector];
}

static void
map_condition(WeatherInfo *info, const gchar *condition)
{
    info->cond.significant = FALSE;
    info->cond.phenomenon = PHENOMENON_NONE;
    info->cond.qualifier = QUALIFIER_NONE;

    if (!condition)
        return;

    if (!strcmp(condition, "CLEAR")) {
        info->sky = SKY_CLEAR;
        return;
    }

    if (!strcmp(condition, "PARTLY_CLOUDY")) {
        info->sky = SKY_SCATTERED;
        return;
    }

    if (!strcmp(condition, "CLOUDY")) {
        info->sky = SKY_BROKEN;
        return;
    }

    if (!strcmp(condition, "OVERCAST")) {
        info->sky = SKY_OVERCAST;
        return;
    }

    if (!strcmp(condition, "LIGHT_RAIN")) {
        info->cond.phenomenon = PHENOMENON_RAIN;
        info->cond.qualifier = QUALIFIER_LIGHT;
    } else if (!strcmp(condition, "RAIN")) {
        info->cond.phenomenon = PHENOMENON_RAIN;
        info->cond.qualifier = QUALIFIER_MODERATE;
    } else if (!strcmp(condition, "HEAVY_RAIN") ||
               !strcmp(condition, "SHOWERS")) {
        info->cond.phenomenon = PHENOMENON_RAIN;
        info->cond.qualifier = QUALIFIER_HEAVY;
    } else if (!strcmp(condition, "LIGHT_SNOW") ||
               !strcmp(condition, "SNOW") ||
               !strcmp(condition, "SNOWFALL")) {
        info->cond.phenomenon = PHENOMENON_SNOW;
        info->cond.qualifier = QUALIFIER_MODERATE;
    } else if (!strcmp(condition, "SLEET")) {
        info->cond.phenomenon = PHENOMENON_ICE_PELLETS;
        info->cond.qualifier = QUALIFIER_MODERATE;
    } else if (!strcmp(condition, "HAIL")) {
        info->cond.phenomenon = PHENOMENON_HAIL;
        info->cond.qualifier = QUALIFIER_MODERATE;
    } else if (g_str_has_prefix(condition, "THUNDERSTORM")) {
        info->cond.phenomenon = PHENOMENON_RAIN;
        info->cond.qualifier = QUALIFIER_THUNDERSTORM;
    } else {
        return;
    }

    info->cond.significant = TRUE;
}

static gboolean
parse_response(WeatherInfo *info,
               const gchar *data,
               gsize length,
               GError **error)
{
    JsonParser *parser = json_parser_new();
    JsonObject *root;
    JsonObject *payload;
    JsonObject *point;
    JsonObject *now;
    const gchar *condition;
    gboolean success = FALSE;

    if (!json_parser_load_from_data(parser, data, length, error))
        goto out;

    JsonNode *root_node = json_parser_get_root(parser);

    if (!JSON_NODE_HOLDS_OBJECT(root_node))
        goto invalid;

    root = json_node_get_object(root_node);

    if (json_object_has_member(root, "errors"))
        goto invalid;

    payload = get_object(root, "data");
    point = get_object(payload, "weatherByPoint");
    now = get_object(point, "now");

    if (!now)
        goto invalid;

    info->temp = TEMP_C_TO_F(get_number(now, "temperature"));
    info->windspeed = WINDSPEED_MS_TO_KNOTS(
        get_number(now, "windSpeed"));

    info->wind = wind_direction(
        get_number(now, "windAngle"));

    condition = get_string(now, "condition");
    map_condition(info, condition);

    info->update = time(NULL);
    info->valid = TRUE;
    info->network_error = FALSE;

    success = TRUE;
    goto out;

invalid:
    g_set_error_literal(error,
                        G_IO_ERROR,
                        G_IO_ERROR_INVALID_DATA,
                        "Invalid Yandex GraphQL response");

out:
    g_object_unref(parser);
    return success;
}

static void
yandex_finish(GObject *source,
              GAsyncResult *result,
              gpointer user_data)
{
    YandexRequest *request = user_data;
    WeatherInfo *info = request->info;
    GError *error = NULL;

    GBytes *bytes = soup_session_send_and_read_finish(
        SOUP_SESSION(source), result, &error);

    if (!error &&
        soup_message_get_status(request->message) != SOUP_STATUS_OK) {
        error = g_error_new(
            G_IO_ERROR,
            G_IO_ERROR_FAILED,
            "Yandex HTTP error: %u",
            soup_message_get_status(request->message));
    }

    if (!error && bytes) {
        gsize length;
        const gchar *data = g_bytes_get_data(bytes, &length);

        parse_response(info, data, length, &error);
    }

    if (!error && !bytes) {
        error = g_error_new_literal(
            G_IO_ERROR,
            G_IO_ERROR_FAILED,
            "Empty Yandex response");
    }

    if (error)
        info->network_error = TRUE;

    request_done(info, error);

    if (error)
        g_error_free(error);

    if (bytes)
        g_bytes_unref(bytes);

    g_object_unref(request->message);
    g_free(request);
}

void
yandex_start_open(WeatherInfo *info)
{
    const gchar *api_key = g_getenv("MATEWEATHER_YANDEX_KEY");

    gchar lat[G_ASCII_DTOSTR_BUF_SIZE];
    gchar lon[G_ASCII_DTOSTR_BUF_SIZE];

    gchar *query;
    gchar *body;

    GBytes *body_bytes;
    SoupMessage *message;
    YandexRequest *request;

    if (!api_key || !*api_key ||
        !info->location ||
        !info->location->latlon_valid) {

        GError *error = g_error_new_literal(
            G_IO_ERROR,
            G_IO_ERROR_INVALID_ARGUMENT,
            "Missing Yandex API key or location coordinates");

        info->network_error = TRUE;
        info->requests_pending++;
        request_done(info, error);
        g_error_free(error);
        return;
    }

    g_ascii_dtostr(lat, sizeof(lat),
        RADIANS_TO_DEGREES(info->location->latitude));

    g_ascii_dtostr(lon, sizeof(lon),
        RADIANS_TO_DEGREES(info->location->longitude));

    query = g_strdup_printf(
        "{ serverTime weatherByPoint(request: { lat: %s, lon: %s }) "
        "{ now { condition temperature feelsLike windAngle windSpeed } } }",
        lat, lon);

    body = g_strdup_printf("{\"query\":\"%s\"}", query);
    g_free(query);

    message = soup_message_new("POST", YANDEX_API_URL);

    soup_message_headers_replace(
        soup_message_get_request_headers(message),
        "X-Yandex-Weather-Key",
        api_key);

    body_bytes = g_bytes_new_take(body, strlen(body));

    soup_message_set_request_body_from_bytes(
        message,
        "application/json",
        body_bytes);

    g_bytes_unref(body_bytes);

    request = g_new0(YandexRequest, 1);
    request->info = info;
    request->message = message;

    info->requests_pending++;

    soup_session_send_and_read_async(
        info->session,
        message,
        G_PRIORITY_DEFAULT,
        NULL,
        yandex_finish,
        request);
}
