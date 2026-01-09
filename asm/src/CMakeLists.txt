set(TARGET asm)

file(GLOB_RECURSE SOURCES LIST_DIRECTORIES true *.h *.cpp)

add_executable(${TARGET} ${SOURCES})
target_link_libraries(${TARGET} assembler)

