cmake_minimum_required(VERSION 3.20)


# ===================[ Target project definition ]===================
# Define project
project(openglFun)

set(SRC_FILES
        libs/glad/src/glad.c

        src/main.cpp

        # Miscs
        src/core/logging.hpp

        # App
        src/core/application.hpp
        src/core/application.cpp

        # Demo layer
        src/demoLayer/demoLayer.hpp
        src/demoLayer/demoLayer.cpp
)

set(INCLUDE_DIRS
        ${GLFW_INCLUDE_DIRS}
        libs/glad/include

        src/
        src/core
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
