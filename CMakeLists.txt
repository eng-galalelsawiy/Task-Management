
cmake_minimum_required(VERSION 3.10)

project(TaskWorkspace LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(task_workspace
        main.cpp
        task_chain.cpp
        task_index.cpp
        undo_log.cpp
        review_line.cpp
        workspace.cpp
        task.h
        task_chain.h
        task_index.h
        task_index.cpp
        undo_log.h
        undo_log.cpp
        review_line.h
        review_line.cpp
        workspace.h
        workspace.cpp
)

target_include_directories(task_workspace PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(MSVC)
    target_compile_options(task_workspace PRIVATE /W4)
else()
    target_compile_options(task_workspace PRIVATE -Wall -Wextra -Wpedantic)
endif()