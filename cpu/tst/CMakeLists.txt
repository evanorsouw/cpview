cmake_minimum_required (VERSION 3.11)

set(TARGET "cpu-test") 

file(GLOB_RECURSE TEST_SOURCES LIST_DIRECTORIES false *.h *.cpp)

set(SOURCES ${TEST_SOURCES} ${SOURCES_UNDER_TEST})

add_executable(${TARGET} ${SOURCES})
add_test(NAME ${TARGET} COMMAND ${TARGET})

target_link_libraries(${TARGET} PUBLIC cpu gtest_main gmock)
target_link_libraries(${TARGET} PUBLIC assembler)

