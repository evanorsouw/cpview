cmake_minimum_required (VERSION 3.11)

set(BINARY "cpu-test") 

file(GLOB_RECURSE TEST_SOURCES LIST_DIRECTORIES false *.h *.cpp)

set(SOURCES ${TEST_SOURCES} ${SOURCES_UNDER_TEST})

add_executable(${BINARY} ${SOURCES})
add_test(NAME ${BINARY} COMMAND ${BINARY})

target_link_libraries(${BINARY} PUBLIC cpu gtest_main gmock)

