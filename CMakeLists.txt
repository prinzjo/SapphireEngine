cmake_minimum_required(VERSION 3.25)

project(SapphireEngine LANGUAGES C CXX)

set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_EXTENSIONS OFF)

set(BUILD_SHARED_LIBS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set_property(GLOBAL PROPERTY GLOBAL_DEPENDS_NO_CYCLES ON)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/CMake)
include(EngineModule)
include(CompilerWarnings)

add_subdirectory(ThirdParty)
add_subdirectory(Engine)
add_subdirectory(Sandbox)
