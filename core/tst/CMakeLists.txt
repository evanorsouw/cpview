cmake_minimum_required (VERSION 3.8)

set(BINARY "core-test") 

file(GLOB_RECURSE TEST_SOURCES LIST_DIRECTORIES false *.h *.cpp)

set(SOURCES ${TEST_SOURCES} ${SOURCES_UNDER_TEST})

add_executable(${BINARY} ${SOURCES} "tff-test.cpp")
add_test(NAME ${BINARY} COMMAND ${BINARY})

target_link_libraries(${BINARY} PUBLIC core gtest_main gmock)

