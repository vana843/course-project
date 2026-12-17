cmake_minimum_required(VERSION 3.15)
project(course_project_cpp CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Русский текст в исходниках: MSVC читает исходники как UTF-8,
# исполняемые строки тоже кодируем в UTF-8.
if (MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(smarthome
    main.cpp
    base_device.cpp
    device_log.cpp
    house.cpp
    lamp.cpp
    motion_sensor.cpp
    zone.cpp
)
