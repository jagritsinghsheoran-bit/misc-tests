cmake_minimum_required(VERSION 3.20)
project(misc-tests LANGUAGES CXX)

# C++23, no compiler extensions, compile_commands.json for editors
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Default to a Debug build when no build type is given
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Warnings everywhere; sanitizers in Debug only
add_compile_options(-Wall -Wextra -Wpedantic)
add_compile_options($<$<CONFIG:Debug>:-fsanitize=address,undefined>
                    $<$<CONFIG:Debug>:-fno-omit-frame-pointer>)
add_link_options($<$<CONFIG:Debug>:-fsanitize=address,undefined>)

# Library "misc" from src/*.cpp, only if there are any
file(GLOB MISC_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
if(MISC_SOURCES)
  add_library(misc ${MISC_SOURCES})
  target_include_directories(misc PUBLIC ${CMAKE_SOURCE_DIR}/include)
endif()

# One executable per tests/*.cpp, named after the file, placed in build/
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tests/*.cpp)
foreach(test_src ${TEST_SOURCES})
  get_filename_component(test_name ${test_src} NAME_WE)
  add_executable(${test_name} ${test_src})
  set_target_properties(${test_name} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
  if(TARGET misc)
    target_link_libraries(${test_name} PRIVATE misc)
  endif()
endforeach()
