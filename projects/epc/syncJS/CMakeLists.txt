cmake_minimum_required(VERSION 3.0)

project(syncJS)

file(GLOB_RECURSE TS_FILES ${CMAKE_CURRENT_SOURCE_DIR}/*.ts)
file(GLOB_RECURSE ALL_FILES ${CMAKE_CURRENT_SOURCE_DIR}/*)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/constants.ts.in ${CMAKE_CURRENT_BINARY_DIR}/ts/constants.ts)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/tsconfig.json ${CMAKE_CURRENT_BINARY_DIR}/ts/tsconfig.json)  

add_custom_command(
    COMMENT "Transpile SyncJS TypeScript"
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/sync.js
    DEPENDS ${ALL_FILES}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMAND tsc --project ${CMAKE_CURRENT_BINARY_DIR}/ts/tsconfig.json)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/sync.js DESTINATION ${C15_INSTALL_PATH}/syncJS)

add_custom_target(syncJS ALL SOURCES ${CMAKE_CURRENT_BINARY_DIR}/sync.js)
