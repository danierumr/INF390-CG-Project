cmake_minimum_required(VERSION 3.20)

project(cg_tp)

# Search libs
find_package(PkgConfig REQUIRED)

set(glfw3_DIR "C:/dev/vcpkg/packages/glfw3_x64-windows/share/glfw3/")
find_package(glfw3 CONFIG REQUIRED)

set(glad_DIR "C:/dev/vcpkg/packages/glad_x64-windows/share/glad/")
find_package(glad CONFIG REQUIRED)

find_package(glm CONFIG REQUIRED)

add_executable(${CMAKE_PROJECT_NAME} src/main.cpp glad/glad.c)

target_include_directories(${CMAKE_PROJECT_NAME}
    PRIVATE ${glad_INCLUDE_DIRS}
)

target_link_libraries(${CMAKE_PROJECT_NAME}
    PUBLIC
    glfw
    glad::glad
    PRIVATE
    glm::glm
)

# Copiar a DLL do GLFW para o diretório de build
add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE_DIR:glfw>/glfw3.dll"  # Caminho onde a DLL está instalada
        $<TARGET_FILE_DIR:${CMAKE_PROJECT_NAME}> # Caminho de saída do executável
)