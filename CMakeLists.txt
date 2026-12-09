cmake_minimum_required(VERSION 3.15)
project(AirlineTickets LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra)
endif()

add_executable(airline
    main.cpp
    models.h
    repository.h
    filters.h
    async_service.h
    export.h
)

target_include_directories(airline PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})