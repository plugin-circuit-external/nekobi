# Nekobi as a WCLAP, see docs/dpf.md in circuit-forge
cmake_minimum_required(VERSION 3.25)
project(nekobi VERSION 1.1.0 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")

set(SRC "${CMAKE_CURRENT_LIST_DIR}/../plugins/Nekobi")
set(CIRCUIT_FORGE_DPF "${CMAKE_CURRENT_LIST_DIR}/../dpf")
include("${CIRCUIT_FORGE}/cmake/circuit-forge-dpf.cmake")

set(BUNDLE "${CMAKE_BINARY_DIR}/nekobi.wclap")
if(EMSCRIPTEN)
    add_executable(nekobi "${SRC}/DistrhoArtworkNekobi.cpp" "${SRC}/DistrhoUINekobi.cpp")
    target_include_directories(nekobi PRIVATE "${CMAKE_CURRENT_LIST_DIR}")
    target_compile_definitions(nekobi PRIVATE NEKOBI_ABOUT_OVERLAY)
    circuit_forge_dpf_editor(nekobi BUNDLE "${BUNDLE}" INFO "${SRC}")
else()
    add_executable(nekobi "${SRC}/DistrhoPluginNekobi.cpp")
    target_compile_definitions(nekobi PRIVATE WCLAP_DPF_VERSION="${PROJECT_VERSION}" WCLAP_DPF_DESCRIPTION="Simple single-oscillator synth based on the Roland TB-303")
    circuit_forge_dpf_module(nekobi BUNDLE "${BUNDLE}" INFO "${SRC}")
endif()
