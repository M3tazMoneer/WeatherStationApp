# Weather Station Application

A C++17 desktop weather forecasting application built with Qt Widgets and Qt Charts. It retrieves current temperatures and seven-day forecasts for selected cities using the Open-Meteo API.

![Weather Station running in Qt Creator](assets/weather-station.png)

## Features
- City selection with stored latitude and longitude.
- Current temperature and seven-day minimum/maximum temperature charts.
- HTTPS requests through libcurl, with no API key required for the endpoint used.
- JSON parsing and validation using RapidJSON.
- Network, HTTP and malformed-response error handling.
- Modular object-oriented architecture with abstract interfaces.

## Architecture

```mermaid
flowchart LR
    UI[Qt MainWindow] --> Cities[City catalog]
    UI --> Curl[libcurl networking]
    Curl --> API[Open-Meteo API]
    API --> Curl
    Curl --> Data[Response buffer]
    Data --> JSON[RapidJSON parser]
    JSON --> UI
```

| Class | Responsibility |
| --- | --- |
| `Cities` | City names and coordinates |
| `Curl` / `CurlAbstract` | HTTP request setup and execution |
| `Data` / `DataAbstract` | Response storage |
| `Rapidjson` / `RapidjsonAbstract` | JSON validation and temperature extraction |
| `MainWindow` | User interaction and chart visualization |

## Build and run

Requirements: C++17 compiler, CMake 3.21+, Qt 5 or 6 with Widgets and Charts, libcurl and RapidJSON. Internet access is required to retrieve forecasts.

Ubuntu example using Qt 5:

```bash
sudo apt update
sudo apt install build-essential cmake qtbase5-dev libqt5charts5-dev libcurl4-openssl-dev rapidjson-dev
git clone https://github.com/M3tazMoneer/WeatherStationApp.git
cd WeatherStationApp/WeatherForecastApp
cmake -S . -B build
cmake --build build -j"$(nproc)"
./build/weather_forecast
```

Alternatively, open `WeatherForecastApp/CMakeLists.txt` in Qt Creator and select a desktop kit with Qt Charts. Select a city and click **Get Weather**.

## Repository structure

- `WeatherForecastApp/Forms/GUI/`: Qt Designer interface.
- `WeatherForecastApp/include/`: headers and abstract interfaces.
- `WeatherForecastApp/Source/`: C++ implementations.
- `WeatherForecastApp/docs/`: technical documentation.

See the [architecture documentation](WeatherForecastApp/docs/ARCHITECTURE.md) and [project report](WeatherForecastApp/docs/PROJECT_REPORT.md).

## Engineering focus

Modern C++, object-oriented programming, modular design, REST API integration, data validation, GUI development and CMake.

Developed by Motaz Moneer Tayfor as part of the Robotics Corner Robotics Diploma.
