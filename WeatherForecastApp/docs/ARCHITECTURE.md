# Architecture

The design mirrors the reference project by separating interface, city data, networking, response storage, and JSON parsing.

```mermaid
classDiagram
    class MainWindow
    class Cities
    class DataAbstract
    class Data
    class CurlAbstract
    class Curl
    class RapidjsonAbstract
    class Rapidjson

    DataAbstract <|-- Data
    CurlAbstract <|-- Curl
    RapidjsonAbstract <|-- Rapidjson
    MainWindow --> Cities
    MainWindow --> Data
    MainWindow --> Curl
    MainWindow --> Rapidjson
    Curl --> DataAbstract
```

## Runtime sequence

```mermaid
sequenceDiagram
    actor User
    participant UI as MainWindow
    participant HTTP as Curl
    participant Buffer as Data
    participant JSON as Rapidjson

    User->>UI: Select city and click Get Weather
    UI->>HTTP: Coordinates and Data object
    HTTP->>Buffer: Append response chunks
    HTTP-->>UI: Request status
    UI->>JSON: Complete response text
    JSON-->>UI: Current, maximum, and minimum temperatures
    UI-->>User: Updated label and chart
```

The `.ui` file defines widget placement and appearance. `mainwindow.cpp` contains behavior only: reading the selected city, running the request, parsing the response, and updating the chart.
