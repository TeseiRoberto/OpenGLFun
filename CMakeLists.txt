cmake_minimum_required(VERSION 3.20)


# ===================[ Target project definition ]===================
# Define project
project(openglFun)

#add_compile_options("-ggdb")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(SRC_FILES
        libs/glad/src/glad.c

        src/main.cpp

        # Miscs
        src/core/logging.hpp

        # Core app
        src/core/application.hpp
        src/core/application.cpp

        # Core graphics
        src/core/graphics/shader.hpp
        src/core/graphics/shader.cpp

        # Demo layer
        src/demoLayer/demoLayer.hpp
        src/demoLayer/demoLayer.cpp
)

set(INCLUDE_DIRS
        ${GLFW_INCLUDE_DIRS}
        libs/glad/include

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
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
        GLFW_INCLUDE_NONE
)
