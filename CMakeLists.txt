cmake_minimum_required(VERSION 3.0.0)
project(my_opengl_project VERSION 0.1.0)

cmake_policy(SET CMP0072 NEW)
set(OpenGL_GL_PREFERENCE GLVND)
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /STACK:100000000")


find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(my_opengl_project src/main.cpp)

add_subdirectory(glad)
target_link_libraries(${PROJECT_NAME} glad)

configure_file(src/shader.vs src/shader.vs  COPYONLY)
configure_file(src/shader.fs src/shader.fs  COPYONLY)


configure_file(models/aviao2.obj models/aviao2.obj  COPYONLY)
configure_file(models/cubo.obj models/cubo.obj  COPYONLY)
configure_file(models/esfera.obj models/esfera.obj COPYONLY)
configure_file(models/esfera_sm.obj models/esfera_sm.obj COPYONLY)
configure_file(models/lena.bmp models/lena.bmp COPYONLY)
configure_file(models/ceu.bmp models/ceu.bmp COPYONLY)
configure_file(models/texture.bmp models/texture.bmp COPYONLY) 



option(BUILD_SHARED_LIBS "Build shared library" ON)
add_subdirectory(glm)
target_link_libraries(${PROJECT_NAME} glm)

target_link_libraries(my_opengl_project 
    glfw
    OpenGL::GL
)


