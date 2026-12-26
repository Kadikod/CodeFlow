cmake_minimum_required(VERSION 3.21)

project(CodeFlow
    VERSION 0.1.0
    DESCRIPTION "Interactive algorithm and data structure visualization"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(CODEFLOW_BUILD_UI "Build the Qt Widgets application" ON)
option(CODEFLOW_BUILD_TESTS "Build GoogleTest targets" ON)

# The algorithm core must configure with no Qt on the machine.
# The execution controller and the desktop shell need Qt.
if(CODEFLOW_BUILD_UI OR CODEFLOW_BUILD_TESTS)
    find_package(Qt6 REQUIRED COMPONENTS Core)
    qt_standard_project_setup()
endif()

if(CODEFLOW_BUILD_UI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets Gui)
endif()

function(codeflow_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

add_subdirectory(src)

if(CODEFLOW_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
