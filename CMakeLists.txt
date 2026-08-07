cmake_minimum_required(VERSION 3.20)
project(InputCheck LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "InputCheck is a native Windows 10 application and must be built on Windows with MSVC.")
endif()
if(NOT MSVC)
  message(FATAL_ERROR "InputCheck requires the Microsoft Visual C++ toolchain.")
endif()
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "InputCheck must be configured for x64.")
endif()

enable_language(RC)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/dist")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/dist")

add_executable(InputCheck WIN32 src/main.cpp src/resources.rc)
target_include_directories(InputCheck PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
set_source_files_properties(src/resources.rc PROPERTIES
  COMPILE_OPTIONS "/I${CMAKE_CURRENT_SOURCE_DIR}/src"
  OBJECT_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/app.manifest")
target_compile_definitions(InputCheck PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX WINVER=0x0A00 _WIN32_WINNT=0x0A00)
target_compile_options(InputCheck PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:/W4>
  $<$<COMPILE_LANGUAGE:CXX>:/permissive->
  $<$<COMPILE_LANGUAGE:CXX>:/EHs-c->
  $<$<COMPILE_LANGUAGE:CXX>:/GR->
  $<$<COMPILE_LANGUAGE:CXX>:/utf-8>)
target_link_libraries(InputCheck PRIVATE user32 gdi32)

if(MSVC)
  target_link_options(InputCheck PRIVATE /MANIFEST:NO)
  target_compile_options(InputCheck PRIVATE
    $<$<AND:$<CONFIG:Release>,$<COMPILE_LANGUAGE:CXX>>:/O2>
    $<$<AND:$<CONFIG:Release>,$<COMPILE_LANGUAGE:CXX>>:/Gy>
    $<$<AND:$<CONFIG:Release>,$<COMPILE_LANGUAGE:CXX>>:/Gw>)
  target_link_options(InputCheck PRIVATE
    $<$<CONFIG:Release>:/OPT:REF>
    $<$<CONFIG:Release>:/OPT:ICF>)
endif()
