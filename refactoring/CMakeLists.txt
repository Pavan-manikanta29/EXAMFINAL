cmake_minimum_required(VERSION 3.12)
project(FactoryMonitor CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(factory_monitor
    src/main.cpp
    src/Sensor.cpp
    src/Machine.cpp
    src/FactoryMonitor.cpp
)

target_include_directories(factory_monitor PRIVATE src)
