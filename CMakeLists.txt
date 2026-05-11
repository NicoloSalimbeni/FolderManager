cmake_minimum_required(VERSION 3.10)
project(Irradiation_setup)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/bin)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
      DOWNLOAD_EXTRACT_TIMESTAMP
      TRUE)
FetchContent_MakeAvailable(googletest)

set(CMAKE_BUILD_TYPE Debug)

include_directories(${CMAKE_CURRENT_LIST_DIR}/include/)
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/src)

enable_testing()
add_subdirectory(tests)
