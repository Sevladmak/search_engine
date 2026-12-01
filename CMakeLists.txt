cmake_minimum_required(VERSION 3.31.0)
project(SearchEngine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)

set(JSON_BuildTests OFF CACHE INTERNAL "")

add_subdirectory(nlohmann_json)
add_executable(SearchEngine Search_engine.cpp Converter_json.cpp Inverted_index.cpp Search_server.cpp)
target_link_libraries(SearchEngine PRIVATE nlohmann_json::nlohmann_json)

include(FetchContent)
FetchContent_Declare(googletest URL https://github.com/google/googletest/archive/609281088cfefc76f9d0ce82e1ff6c30cc3591e5.zip)
include_directories(${gtest_SOURCE_DIR}/include ${gtest_SOURCE_DIR})
set(gtest disable pthreadson)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
enable_testing()
target_link_libraries(SearchEngine PRIVATE gtest_main)
include(GoogleTest)
gtest_discover_tests(SearchEngine)