# Weather Forecast Application

This version follows the class and folder design shown in the reference screenshots. The interface is stored in a real Qt Designer file, `Forms/GUI/mainwindow.ui`, while C++ classes handle cities, response storage, libcurl networking, RapidJSON parsing, and chart display.

## Project structure

```text
WeatherForecastApp/
├── Forms/
│   └── GUI/
│       └── mainwindow.ui
├── include/
│   ├── Cities/
│   │   └── Cities.h
│   ├── Data/
│   │   ├── Data.h
│   │   └── DataAbstract.h
│   ├── GUI/
│   │   └── mainwindow.h
│   ├── Json/
│   │   ├── Rapidjson.h
│   │   └── RapidjsonAbstract.h
│   └── Networking/
│       ├── Curl.h
│       └── CurlAbstract.h
├── Source/
│   ├── Cities/Cities.cpp
│   ├── Data/Data.cpp
│   ├── GUI/mainwindow.cpp
│   ├── Json/Rapidjson.cpp
│   ├── Networking/Curl.cpp
│   └── main.cpp
└── CMakeLists.txt
```

## Class roles

| Class | Responsibility |
| --- | --- |
| `Cities` | Stores city names and their latitude and longitude. |
| `DataAbstract` | Defines how downloaded response bytes are stored. |
| `Data` | Collects response chunks received by libcurl. |
| `CurlAbstract` | Defines the request initialization, setup, and execution stages. |
| `Curl` | Builds the Open-Meteo URL and performs the HTTPS request. |
| `RapidjsonAbstract` | Defines accessors for parsed weather values. |
| `Rapidjson` | Validates the JSON and extracts current, maximum, and minimum temperatures. |
| `MainWindow` | Connects the Designer widgets to the weather classes and draws the chart. |

## Ubuntu setup

```bash
sudo apt update
sudo apt install build-essential cmake qtbase5-dev libqt5charts5-dev \
  libcurl4-openssl-dev rapidjson-dev
```

If you use the Qt online installer and a Qt 6 kit, install the Qt Charts component for that kit. The CMake project supports both Qt 5 and Qt 6.

## Open in Qt Creator

1. Select **File → Open File or Project**.
2. Choose the root `CMakeLists.txt`.
3. Select a Desktop Qt kit that includes Qt Charts.
4. Click **Configure Project**.
5. Build and run the `weather_forecast` target.

Double-click `Forms/GUI/mainwindow.ui` to edit the interface visually in Qt Designer.

## Command-line build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j"$(nproc)"
./build/weather_forecast
```

## Application flow

1. `MainWindow` fills the combo box from `Cities`.
2. The user selects a city and clicks **Get Weather**.
3. `Curl` downloads a seven-day Open-Meteo JSON response into `Data`.
4. `Rapidjson` extracts the current temperature and daily minimum and maximum values.
5. `MainWindow` updates the current-weather label and draws two line series.

No API key is required for the public Open-Meteo endpoint used by this project.
