cmake_minimum_required(VERSION 3.28)
project(Card VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(raylib REQUIRED)

file(GLOB files
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.*"
)

add_executable(${PROJECT_NAME} ${files})

add_custom_target(copy_resources ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${PROJECT_SOURCE_DIR}/src/resources
        ${PROJECT_BINARY_DIR}/src/resources
        COMMENT "Copying resources into binary directory"
)

add_dependencies(${PROJECT_NAME} copy_resources)

target_link_libraries(${PROJECT_NAME}
        raylib
)