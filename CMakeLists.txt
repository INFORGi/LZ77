cmake_minimum_required(VERSION 3.10)

set(PROJECT_NAME LZ77)

project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.cpp
    src/Hasher.h
)

add_executable(${PROJECT_NAME} ${SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE src)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
  COMMAND $<TARGET_FILE:${PROJECT_NAME}>
  COMMENT "Запуск проекта после сборки"
)
