cmake_minimum_required(VERSION 3.20)
project(OptiScalerMeshLODTests LANGUAGES CXX)

enable_testing()

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../..")
set(MESHOPT "${ROOT}/external/meshoptimizer/src")
if(NOT EXISTS "${MESHOPT}/meshoptimizer.h")
    message(FATAL_ERROR "Initialize the pinned meshoptimizer submodule: git submodule update --init external/meshoptimizer")
endif()

add_executable(mesh_lod_tests
    MeshLODTests.cpp
    "${ROOT}/OptiScaler/mesh_lod/MeshLOD.cpp"
    "${MESHOPT}/allocator.cpp"
    "${MESHOPT}/simplifier.cpp")
target_compile_features(mesh_lod_tests PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(mesh_lod_tests PRIVATE /fp:precise)
endif()
add_test(NAME mesh_lod_tests COMMAND mesh_lod_tests)
