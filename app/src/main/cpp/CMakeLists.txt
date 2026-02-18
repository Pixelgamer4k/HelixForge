cmake_minimum_required(VERSION 3.22.1)
project("helixforge")

# Explicit NDK Vulkan + hardware_buffer paths for clean CI build
if(DEFINED ANDROID_NDK)
  include_directories(${ANDROID_NDK}/sysroot/usr/include)
  include_directories(${ANDROID_NDK}/sysroot/usr/include/aarch64-linux-android)
endif()

add_library(helixforge SHARED
        native-lib.cpp)

find_library(log-lib log)
find_library(android-lib android)
find_library(vulkan-lib vulkan)

target_link_libraries(helixforge
        ${log-lib}
        ${android-lib}
        ${vulkan-lib})
