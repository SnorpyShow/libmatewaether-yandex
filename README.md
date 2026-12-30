libmateweather-yandex

Yandex Weather provider for MATE Weather.

An experimental alternative weather provider for "MATE Weather" (https://github.com/mate-desktop/libmateweather), powered by the Yandex Weather GraphQL API.

Features

- Fetches current weather conditions from Yandex Weather.
- Uses geographic coordinates of the selected MATE Weather location.
- Maps Yandex weather conditions to MATE Weather's internal weather types.
- Converts temperature and wind speed to the units expected by libmateweather.
- Uses libsoup 3 for asynchronous HTTP requests.
- Parses API responses with JSON-GLib.

Requirements

- MATE Desktop
- GLib
- GTK
- libsoup 3
- JSON-GLib
- libxml2
- MATE Common ("mate-autogen")
- A valid Yandex Weather API key

Building

Clone the repository:

git clone https://github.com/YOUR_USERNAME/libmateweather-yandex.git
cd libmateweather-yandex

Install the required build dependencies. On Arch Linux, for example:

sudo pacman -S base-devel git mate-common glib2-devel \
    json-glib libsoup3 libxml2 gtk3

Generate the build system:

./autogen.sh --prefix=/usr

Compile:

make -j"$(nproc)"

Install:

sudo make install
sudo ldconfig

Configuration

The provider reads the API key from the "MATEWEATHER_YANDEX_KEY" environment variable.

Set your API key before launching MATE Weather:

export MATEWEATHER_YANDEX_KEY="YOUR_API_KEY"

Launch the weather applet from the same environment:

mateweather

Do not commit your API key or publish it in source code.

Current limitations

This is an experimental implementation.

- Only current weather data is currently requested.
- Forecast data is not yet implemented.
- METAR and IWIN providers are replaced by the Yandex provider in the current implementation.
- A valid location with geographic coordinates is required.
- A valid Yandex Weather API key is required.

Project status

Work in progress. The implementation has been successfully compiled and tested locally on Arch Linux with MATE.

Contributions, bug reports and testing are welcome.

Credits

- "MATE Desktop" (https://mate-desktop.org/)
- "libmateweather" (https://github.com/mate-desktop/libmateweather)
- "Yandex Weather API" (https://yandex.com/dev/weather/)

License

This project is based on libmateweather. See the original repository's license and retain all applicable copyright notices.
