cmake_minimum_required(VERSION 3.21)

project(WeatherForecastApp VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/Forms/GUI")

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Widgets Charts)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Widgets Charts)
find_package(CURL REQUIRED)

# Prefer a system installation such as Ubuntu's rapidjson-dev package.
# Otherwise, download the official release during CMake configuration.
find_path(RAPIDJSON_INCLUDE_DIR rapidjson/document.h)
if(NOT RAPIDJSON_INCLUDE_DIR)
    include(FetchContent)
    set(RAPIDJSON_BUILD_DOC OFF CACHE BOOL "" FORCE)
    set(RAPIDJSON_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(RAPIDJSON_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        rapidjson
        URL https://github.com/Tencent/rapidjson/archive/refs/tags/v1.1.0.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(rapidjson)
    set(RAPIDJSON_INCLUDE_DIR "${rapidjson_SOURCE_DIR}/include")
endif()

set(PROJECT_FORMS
    Forms/GUI/mainwindow.ui
)

set(PROJECT_HEADERS
    include/Cities/Cities.h
    include/Data/DataAbstract.h
    include/Data/Data.h
    include/GUI/mainwindow.h
    include/Json/RapidjsonAbstract.h
    include/Json/Rapidjson.h
    include/Networking/CurlAbstract.h
    include/Networking/Curl.h
)

set(PROJECT_SOURCES
    Source/main.cpp
    Source/Cities/Cities.cpp
    Source/Data/Data.cpp
    Source/GUI/mainwindow.cpp
    Source/Json/Rapidjson.cpp
    Source/Networking/Curl.cpp
)

add_executable(weather_forecast
    ${PROJECT_FORMS}
    ${PROJECT_HEADERS}
    ${PROJECT_SOURCES}
)

target_include_directories(weather_forecast
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${RAPIDJSON_INCLUDE_DIR}"
)

target_link_libraries(weather_forecast
    PRIVATE
        Qt${QT_VERSION_MAJOR}::Core
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Charts
        CURL::libcurl
)

if(MSVC)
    target_compile_options(weather_forecast PRIVATE /W4 /permissive-)
else()
    target_compile_options(weather_forecast PRIVATE -Wall -Wextra -Wpedantic)
endif()

source_group("Forms/GUI" FILES ${PROJECT_FORMS})
source_group("Header Files" FILES ${PROJECT_HEADERS})
source_group("Source Files" FILES ${PROJECT_SOURCES})

install(TARGETS weather_forecast RUNTIME DESTINATION bin BUNDLE DESTINATION .)
