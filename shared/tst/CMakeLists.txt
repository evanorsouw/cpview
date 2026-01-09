cmake_minimum_required (VERSION 3.11)

set(TARGET "core-test") 

file(GLOB_RECURSE TEST_SOURCES LIST_DIRECTORIES false *.h *.cpp)

set(SOURCES ${TEST_SOURCES} ${SOURCES_UNDER_TEST})

add_executable(${TARGET} ${SOURCES})
add_test(NAME ${TARGET} COMMAND ${TARGET})

target_link_libraries(${TARGET} PUBLIC core gtest_main gmock)

