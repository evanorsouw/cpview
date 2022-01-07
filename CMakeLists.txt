cmake_minimum_required (VERSION 3.8)
project ("digitalsim")

set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)

message("configuring ${PROJECT_NAME} - ${CMAKE_BUILD_TYPE} (${CMAKE_ROOT})")

message("setting std=c++17 for all targets")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
set(CMAKE_CXX_STANDARD 17)
set(gtest_force_shared_crt ON)

#set(CMAKE_PREFIX_PATH /opt/qt/5.13.1/gcc_64)
#find_package(Qt5 COMPONENTS Widgets Network REQUIRED)

enable_testing()

# Include sub-projects.
add_subdirectory(core)
add_subdirectory(playground)
add_subdirectory(cpu)
add_subdirectory(3rdparty/googletest) 