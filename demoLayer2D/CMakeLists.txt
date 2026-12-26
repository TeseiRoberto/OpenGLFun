cmake_minimum_required(VERSION 3.20)


# ===================[ Target project definition ]===================
# Define project
project(demolayer2D)

#add_compile_options("-ggdb")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(SRC_FILES

        src/main.cpp
        src/demoLayer2D.hpp
        src/demoLayer2D.cpp
)

set(INCLUDE_DIRS
        ${oglfun_core_INCLUDE_DIRS}
        src/
)


add_executable(${PROJECT_NAME}
        ${SRC_FILES}
)

target_include_directories(${PROJECT_NAME} PRIVATE
        ${INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
        oglfun_core
)


# At onfigure time, create symbolic link to the "resources" folder
# or copy the entire folder if sym link cannot be created
FILE(
        CREATE_LINK
                "${CMAKE_CURRENT_SOURCE_DIR}/resources"
                "${CMAKE_CURRENT_BINARY_DIR}/resources"
                SYMBOLIC COPY_ON_ERROR
)
