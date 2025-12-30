cmake_minimum_required (VERSION 3.11)
project ("digitalsim")

set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)

find_program(CCACHE_FOUND ccache)
if(CCACHE_FOUND)
    set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE ccache)
    set_property(GLOBAL PROPERTY RULE_LAUNCH_LINK ccache)
endif(CCACHE_FOUND)

message("configuring ${PROJECT_NAME} - ${CMAKE_BUILD_TYPE} (${CMAKE_ROOT})")

message("setting std=c++20 for all targets")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
set(CMAKE_CXX_STANDARD 20)
set(gtest_force_shared_crt ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

#set(CMAKE_AUTOUIC ON)
#set(CMAKE_AUTOMOC ON)
#set(CMAKE_AUTORCC ON)
#set(CMAKE_PREFIX_PATH "d:\\Qt\\6.2.3\\msvc2019_64")
#find_package(Qt6 COMPONENTS Widgets REQUIRED)

enable_testing()

# Include sub-projects.
add_subdirectory(core)
add_subdirectory(playground)
add_subdirectory(cpu)
#add_subdirectory(gui)
add_subdirectory(assembler)
add_subdirectory(asm)
add_subdirectory(3rdparty/googletest) 