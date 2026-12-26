add_library(codeflow_core STATIC
    core/AlgorithmMetadata.cpp
    core/ExecutionTrace.cpp
    core/TracePlayer.cpp
    core/ArrayInput.cpp
)
target_include_directories(codeflow_core PUBLIC ${CMAKE_SOURCE_DIR}/include)
codeflow_warnings(codeflow_core)

if(CODEFLOW_BUILD_UI OR CODEFLOW_BUILD_TESTS)
    add_library(codeflow_engine STATIC
        core/ExecutionController.cpp
        ${CMAKE_SOURCE_DIR}/include/core/ExecutionController.h
    )
    target_include_directories(codeflow_engine PUBLIC ${CMAKE_SOURCE_DIR}/include)
    target_link_libraries(codeflow_engine PUBLIC codeflow_core Qt6::Core)
    codeflow_warnings(codeflow_engine)

    add_library(codeflow_services STATIC
        services/RecentAlgorithms.cpp
    )
    target_include_directories(codeflow_services PUBLIC ${CMAKE_SOURCE_DIR}/include)
    target_link_libraries(codeflow_services PUBLIC Qt6::Core)
    codeflow_warnings(codeflow_services)
endif()

if(CODEFLOW_BUILD_UI)
    qt_add_executable(CodeFlow
        ../app/main.cpp
        ui/MainWindow.cpp
        ui/DashboardPage.cpp
        ui/SortingPage.cpp
        ui/SearchingPage.cpp
        ui/GraphPage.cpp
        ui/DataStructuresPage.cpp
        ui/ComparisonPage.cpp
        ui/SectionIntro.cpp
        ui/widgets/ExecutionToolbar.cpp
        ${CMAKE_SOURCE_DIR}/include/ui/MainWindow.h
        ${CMAKE_SOURCE_DIR}/include/ui/DashboardPage.h
        ${CMAKE_SOURCE_DIR}/include/ui/widgets/ExecutionToolbar.h
        ${CMAKE_SOURCE_DIR}/resources/codeflow.qrc
    )
    target_include_directories(CodeFlow PRIVATE ${CMAKE_SOURCE_DIR}/include)
    target_link_libraries(CodeFlow PRIVATE
        codeflow_engine
        codeflow_services
        Qt6::Widgets
        Qt6::Gui
    )
    target_compile_definitions(CodeFlow PRIVATE "CODEFLOW_VERSION=\"${PROJECT_VERSION}\"")
    codeflow_warnings(CodeFlow)
endif()
