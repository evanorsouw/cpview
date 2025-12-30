set(BINARY assembler)

file(GLOB_RECURSE SOURCES LIST_DIRECTORIES true *.h *.cpp)

add_library(${BINARY} STATIC ${SOURCES} "operand.h")
target_include_directories(${BINARY} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(${BINARY} PUBLIC)

set_target_properties(${BINARY} PROPERTIES MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set_target_properties(${BINARY} PROPERTIES LINKER_LANGUAGE CXX) 
 
#target_link_libraries(${BINARY} core) 
