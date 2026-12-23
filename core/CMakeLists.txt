cmake_minimum_required(VERSION 3.20)


# ===================[ Target project definition ]===================
# Define project
project(oglfun_core)

#add_compile_options("-ggdb")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# Directory in which third party libs are stored
set(LIBS_DIR
        ${CMAKE_CURRENT_SOURCE_DIR}/../libs
)


# Add dependencies
add_subdirectory(${LIBS_DIR}/glm BINARY_DIR)

set(SRC_FILES

        # External libraries
        ${LIBS_DIR}/glad/src/glad.c
        ${LIBS_DIR}/stbImage/stb_image.h
        ${LIBS_DIR}/stbImage/stb_image.cpp

        # Miscs
        src/logging.hpp

        # Core app
        src/application.hpp
        src/application.cpp

        # Core graphics
        src/graphics/shader.hpp
        src/graphics/shader.cpp
        src/graphics/abstractTexture.hpp
        src/graphics/abstractTexture.cpp
        src/graphics/texture.hpp
        src/graphics/texture.cpp
)

set(INCLUDE_DIRS
        ${GLFW_INCLUDE_DIRS}
        ${LIBS_DIR}/glad/include
        ${LIBS_DIR}/stbImage
        ${LIBS_DIR}/glm/

        src/
        src/layers
        src/graphics
)


add_library(${PROJECT_NAME}
        ${SRC_FILES}
)

target_include_directories(${PROJECT_NAME} PUBLIC
        ${INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PUBLIC
        glfw
        glm
)

target_compile_definitions(${PROJECT_NAME} PUBLIC
        GLFW_INCLUDE_NONE
)
