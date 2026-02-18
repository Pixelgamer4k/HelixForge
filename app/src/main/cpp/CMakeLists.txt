cmake_minimum_required(VERSION 3.22.1)
project("helixforge")

add_library(helixforge SHARED
        native-lib.cpp)

find_library(log-lib log)
find_library(android-lib android)
find_library(vulkan-lib vulkan)

target_link_libraries(helixforge
        ${log-lib}
        ${android-lib}
        ${vulkan-lib})
