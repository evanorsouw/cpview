set(BINARY xplayground)

file(GLOB_RECURSE SOURCES LIST_DIRECTORIES true *.h *.cpp)

add_executable(${BINARY} ${SOURCES})
target_link_libraries(${BINARY} core cpu assembler)

