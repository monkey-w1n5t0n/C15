cmake_minimum_required(VERSION 3.2)

project(C15)

include(CTest)
include(cmake/NL.cmake)

set(DOWNLOAD_CACHE_DIR "${CMAKE_BINARY_DIR}/../nonlinear-labs-download-cache" CACHE PATH "where to store downloaded files and re-useable build artifacts")
set(TARGET_PLATFORM "devpc" CACHE STRING "Which target to build for: devpc | epc | epc2 | bbb | playcontroller")

message("Target platform is: ${TARGET_PLATFORM}")
message("Downloads and re-useable build artifacts are stored in ${DOWNLOAD_CACHE_DIR}")
add_definitions(-DTARGET_PLATFORM="${TARGET_PLATFORM}")

add_subdirectory(projects)
add_subdirectory(build-tools)

# TODOS Buildsystem 
# - use new NL server as download source
# - optional: build in ram?
# - ccache for epc builds?
# - optional: cache prebuilt buildroot   

# Done
# - optional: cache unsquashed arch linux
# - mount --bind statt mv?
# - share ccache between builds 
# - configureable download dir 


