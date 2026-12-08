cmake_minimum_required(VERSION 3.20)

project(Lighting LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

set(SHADER_FILES
    fragmentShader.fs
    fragmentShaderForGouraudShading.fs
    fragmentShaderForPhongShading.fs
    vertexShader.vs
    vertexShaderForGouraudShading.vs
    vertexShaderForPhongShading.vs
)

set(GLAD_C_SOURCE
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/glad/glad.c"
)
set(GLAD_INCLUDE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/glad/include"
)

if(NOT EXISTS "${GLAD_C_SOURCE}")
    set(GLAD_C_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/../../Lighting/vendor/glad/glad.c")
endif()
if(NOT EXISTS "${GLAD_INCLUDE_DIR}")
    set(GLAD_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../Lighting/vendor/glad/include")
endif()

if(NOT EXISTS "${GLAD_C_SOURCE}")
    message(FATAL_ERROR "GLAD source not found. Supply vendor/glad/glad.c or install the project GLAD files before configuring.")
endif()

if(NOT EXISTS "${GLAD_INCLUDE_DIR}")
    message(FATAL_ERROR "GLAD include directory not found. Supply vendor/glad/include or install the project GLAD headers before configuring.")
endif()

add_executable(Lighting
    main.cpp
    ${GLAD_C_SOURCE}
    basic_camera.h
    camera.h
    pointLight.h
    shader.h
    sphere.h
    spotlight.h
    spotLight.h
    ${SHADER_FILES}
)

target_include_directories(Lighting PRIVATE
    "${GLAD_INCLUDE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(Lighting PRIVATE
    glfw
    glm::glm
    OpenGL::GL
)

set_target_properties(Lighting PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

add_custom_target(LightingShaders ALL)
foreach(SHADER_FILE IN LISTS SHADER_FILES)
    add_custom_command(TARGET LightingShaders POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/${SHADER_FILE}"
            "${CMAKE_BINARY_DIR}/bin/${SHADER_FILE}"
        VERBATIM
    )
endforeach()

add_dependencies(Lighting LightingShaders)
