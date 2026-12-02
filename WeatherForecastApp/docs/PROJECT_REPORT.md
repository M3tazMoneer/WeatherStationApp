# Project implementation report

## Objective

The application retrieves current weather and a seven-day temperature forecast for a selected city. It displays the current value and plots daily maximum and minimum temperatures in a Qt desktop interface.

## Reference-design coverage

| Reference feature | Implementation |
| --- | --- |
| Qt Designer form | `Forms/GUI/mainwindow.ui` |
| City combo box | Filled through `Cities::GetCities()` |
| Coordinate lookup | `Cities::GetAxis()` |
| Separate response class | `Data` implements `DataAbstract` |
| Staged libcurl class | `Curl_Init`, `Curl_Setup`, and `Curl_Perform` |
| Abstract networking API | `CurlAbstract` |
| RapidJSON wrapper | `Rapidjson` implements `RapidjsonAbstract` |
| Current temperature | Displayed in `weatherLabel` |
| Seven-day graph | Dark-red maximum and dark-blue minimum line series |
| Error reporting | Network, HTTP, API, and malformed-JSON messages |

## Improvements retained

The implementation follows the reference organization while using `std::string` instead of manually allocated character buffers. It checks unknown cities, connection failures, HTTP status codes, invalid JSON, missing response fields, and inconsistent array lengths.

## Build dependencies

- C++17 compiler
- CMake 3.21 or later
- Qt Widgets and Qt Charts
- libcurl
- RapidJSON
