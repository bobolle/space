cmake_minimum_required(VERSION 3.16)
project(space)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

add_library(glad STATIC lib/glad/src/glad.c)
target_include_directories(glad PUBLIC lib/glad/include)

add_executable(space src/main.cc)

set(SPACE_FILES
  ${CMAKE_SOURCE_DIR}/src/space_render.cc
  ${CMAKE_SOURCE_DIR}/src/space_render.hh

  ${CMAKE_SOURCE_DIR}/src/space_shader.cc
  ${CMAKE_SOURCE_DIR}/src/space_shader.hh
)

add_library(space_lib OBJECT ${SPACE_FILES})

target_link_libraries(space_lib
  PUBLIC
    glad
)

target_link_libraries(space
  PRIVATE
    space_lib
    glad
    OpenGL::GL
    glfw
)

if (glm_FOUND)
  target_include_directories(space PRIVATE ${GLM_INCLUDE_DIRS})
endif()
