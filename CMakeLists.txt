cmake_minimum_required(VERSION 3.16)
project(radio_unit_frame_lab VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_library(radio_unit
    src/frame_validator.cpp
    src/radio_unit.cpp
)
target_include_directories(radio_unit PUBLIC include)
if(MSVC)
    target_compile_options(radio_unit PRIVATE /W4 /permissive-)
else()
    target_compile_options(radio_unit PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(radio_unit_demo src/main.cpp)
target_link_libraries(radio_unit_demo PRIVATE radio_unit)

if(BUILD_TESTING)
    add_executable(radio_unit_tests tests/test_radio_unit.cpp)
    target_link_libraries(radio_unit_tests PRIVATE radio_unit)
    add_test(NAME radio_unit_tests COMMAND radio_unit_tests)
endif()
