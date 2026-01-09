set(TARGET assembler)

file(GLOB_RECURSE SOURCES LIST_DIRECTORIES true *.h *.cpp)

add_library(${TARGET} STATIC ${SOURCES} )
target_include_directories(${TARGET} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(${TARGET} PUBLIC)

set_target_properties(${TARGET} PROPERTIES MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set_target_properties(${TARGET} PROPERTIES LINKER_LANGUAGE CXX) 
 
target_link_libraries(${TARGET} cpu) 
target_link_libraries(${TARGET} rapidjson)
target_link_libraries(${TARGET} shared) 
