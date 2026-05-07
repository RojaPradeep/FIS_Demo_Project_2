cmake_minimum_required(VERSION 3.20)

project(SystemMonitor
    VERSION 1.0
    DESCRIPTION "Realtime System Monitoring Dashboard (C++23)"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(system_monitor
    src/main.cpp
    src/SystemMetrics.cpp
    src/AppServer.cpp
    src/AlertManager.cpp
    src/MetricsHistory.cpp
)


target_include_directories(system_monitor
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/external
)
