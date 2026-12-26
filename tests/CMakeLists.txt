include(FetchContent)

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

add_executable(codeflow_tests
    main.cpp
    core/AlgorithmMetadataTest.cpp
    core/ArrayInputTest.cpp
    core/TracePlayerTest.cpp
    core/ExecutionControllerTest.cpp
    services/RecentAlgorithmsTest.cpp
    integration/PlaybackFlowTest.cpp
)

target_include_directories(codeflow_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(codeflow_tests PRIVATE
    codeflow_core
    codeflow_engine
    codeflow_services
    Qt6::Core
    GTest::gtest
)
codeflow_warnings(codeflow_tests)
set_target_properties(codeflow_tests PROPERTIES AUTOMOC OFF)

add_test(NAME codeflow_tests COMMAND codeflow_tests)

if(WIN32)
    get_filename_component(CODEFLOW_MINGW_BIN "${CMAKE_CXX_COMPILER}" DIRECTORY)
    set_property(TEST codeflow_tests PROPERTY ENVIRONMENT_MODIFICATION
        "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>"
        "PATH=path_list_prepend:${CODEFLOW_MINGW_BIN}"
    )
endif()
