cmake_minimum_required(VERSION 3.25)

project(CRTScan LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(CRTScan SHARED
    src/PluginMain.cpp
    src/ProfilerConfig.cpp
    src/ModuleRegistry.cpp
    src/ThreadRegistry.cpp
    src/ThreadSampler.cpp
    src/SampleAggregator.cpp
    src/CaptureSession.cpp
    src/ReportWriter.cpp
)

target_include_directories(CRTScan
    PRIVATE
        include
)

# TODO: Integrate CommonLibSSE NG package discovery and linking.
# TODO: Add SKSE/REL setup and game version gating for AE 1.6.1170.

if(MSVC)
    target_compile_options(CRTScan
        PRIVATE
            /W4
            /permissive-
            /EHsc
            /Zc:__cplusplus
            /Zc:preprocessor
    )
endif()
