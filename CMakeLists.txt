cmake_minimum_required(VERSION 3.20)


# ===================[ Target project definition ]===================
# Define project
project(openglFun)

#add_compile_options("-ggdb")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add dependencies
add_subdirectory(libs/glm)

set(SRC_FILES

        # External libraries
        libs/glad/src/glad.c
        libs/stbImage/stb_image.h
        libs/stbImage/stb_image.cpp

        src/main.cpp

        # Miscs
        src/core/logging.hpp

        # Core app
        src/core/application.hpp
        src/core/application.cpp

        # Core graphics
        src/core/graphics/shader.hpp
        src/core/graphics/shader.cpp
        src/core/graphics/abstractTexture.hpp
        src/core/graphics/abstractTexture.cpp
        src/core/graphics/texture.hpp
        src/core/graphics/texture.cpp

        # Demo layer
        src/demoLayer/src/demoLayer.hpp
        src/demoLayer/src/demoLayer.cpp
)

set(INCLUDE_DIRS
        ${GLFW_INCLUDE_DIRS}
        libs/glad/include
        libs/stbImage
        libs/glm/

        src/
        src/core
        src/core/graphics
)


add_executable(${PROJECT_NAME}
        ${SRC_FILES}
)

target_include_directories(${PROJECT_NAME} PRIVATE
        ${INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
        glfw
        glm
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
        GLFW_INCLUDE_NONE
)
