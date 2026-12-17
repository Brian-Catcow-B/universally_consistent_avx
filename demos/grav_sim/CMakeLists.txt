cmake_minimum_required(VERSION 3.10)

project(grav_sim)

file(GLOB SRCS "${CMAKE_CURRENT_SOURCE_DIR}/*.c")

add_executable(${PROJECT_NAME} ${SRCS})
target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../c/
)
target_link_libraries(${PROJECT_NAME} PUBLIC m)
target_link_libraries(${PROJECT_NAME} PUBLIC raylib)

