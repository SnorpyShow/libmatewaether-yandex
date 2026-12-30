# 🌤️ libmateweather-yandex

```{=html}
<p align="center">
```
`<strong>`{=html}Yandex Weather provider for MATE
Desktop`</strong>`{=html} `<br>`{=html} An alternative weather backend
powered by the Yandex Weather GraphQL API.
```{=html}
</p>
```
```{=html}
<p align="center">
```
`<img src="https://img.shields.io/badge/status-experimental-orange?style=flat-square" alt="Experimental">`{=html}
`<img src="https://img.shields.io/badge/platform-Linux-blue?style=flat-square" alt="Linux">`{=html}
`<img src="https://img.shields.io/badge/language-C-555555?style=flat-square" alt="C">`{=html}
`<img src="https://img.shields.io/badge/license-LGPL--2.1%20%2F%20GPL--2.0-blue?style=flat-square" alt="License">`{=html}
```{=html}
</p>
```

------------------------------------------------------------------------

## 📖 About

**libmateweather-yandex** is an experimental modification of [MATE
libmateweather](https://github.com/mate-desktop/libmateweather) that
introduces Yandex Weather as a weather data provider.

The project uses the Yandex Weather GraphQL API to retrieve current
weather conditions based on the selected location's geographic
coordinates.

The goal is to bring Yandex Weather data to the native MATE Weather
applet.

## ✨ Features

-   🌡️ Current temperature
-   🌧️ Weather condition mapping
-   💨 Wind speed and direction
-   📍 Location-based weather requests
-   ⚡ Asynchronous HTTP requests
-   🔐 API key supplied through an environment variable
-   📦 JSON response parsing with JSON-GLib

## 📋 Requirements

-   Linux
-   MATE Desktop Environment
-   GLib
-   GTK 3
-   libsoup 3
-   JSON-GLib
-   libxml2
-   Autotools
-   MATE Common build tools
-   A valid Yandex Weather API key

## 🛠️ Building from source

Choose your distribution and install the required dependencies.

### Arch Linux

``` bash
sudo pacman -S --needed \
    base-devel \
    git \
    mate-common \
    glib2-devel \
    gtk3 \
    libsoup3 \
    json-glib \
    libxml2 \
    gtk-doc \
    intltool \
    yelp-tools
```

### Debian / Ubuntu

``` bash
sudo apt update

sudo apt install \
    build-essential \
    git \
    autoconf \
    autoconf-archive \
    automake \
    gettext \
    autopoint \
    intltool \
    libtool \
    pkg-config \
    mate-common \
    libglib2.0-dev \
    libgtk-3-dev \
    libsoup-3.0-dev \
    libjson-glib-dev \
    libxml2-dev \
    gtk-doc-tools \
    yelp-tools
```

### Fedora

``` bash
sudo dnf install \
    gcc \
    gcc-c++ \
    make \
    git \
    autoconf \
    autoconf-archive \
    automake \
    gettext \
    intltool \
    libtool \
    pkgconf-pkg-config \
    mate-common \
    glib2-devel \
    gtk3-devel \
    libsoup3-devel \
    json-glib-devel \
    libxml2-devel \
    gtk-doc \
    yelp-tools
```

### Clone the repository

``` bash
git clone https://github.com/SnorpyShow/libmatewaether-yandex.git
cd libmatewaether-yandex
```

### Generate the build system

``` bash
./autogen.sh --prefix=/usr
```

### Compile

``` bash
make -j"$(nproc)"
```

### Install

``` bash
sudo make install
sudo ldconfig
```

## 🔑 Configuration

The Yandex Weather API key is read from the following environment
variable:

``` bash
MATEWEATHER_YANDEX_KEY
```

Set your API key:

``` bash
export MATEWEATHER_YANDEX_KEY="YOUR_API_KEY"
```

Launch the MATE Weather applet from the same terminal session:

``` bash
mateweather
```

> **Security:** Never hardcode your API key into the source code or
> commit it to Git. Keep your credentials private.

## ⚠️ Current limitations

This project is experimental and currently focuses on current weather
conditions.

-   Forecast data is not implemented.
-   METAR and IWIN providers are replaced by Yandex in the current
    implementation.
-   A valid API key is required.
-   Weather locations must have valid geographic coordinates.
-   API errors and unexpected responses may affect weather updates.

## 🗺️ Roadmap

-   [ ] Improve API error handling
-   [ ] Add forecast support
-   [ ] Improve weather condition mapping
-   [ ] Add humidity and atmospheric pressure
-   [ ] Improve configuration and API key management
-   [ ] Test on additional Linux distributions

## 🤝 Credits

-   [MATE Desktop](https://mate-desktop.org/)
-   [MATE
    libmateweather](https://github.com/mate-desktop/libmateweather)
-   [Yandex Weather API](https://yandex.com/dev/weather/)

## 📜 License

This project is based on MATE libmateweather.

The original project provides licensing under **GNU Lesser General
Public License v2.1 or GNU General Public License v2.0**.

See the original repository and included license files for the
applicable terms.

------------------------------------------------------------------------

```{=html}
<p align="center">
```
Made for MATE Desktop users who want another weather source. 🌤️
```{=html}
</p>
```
