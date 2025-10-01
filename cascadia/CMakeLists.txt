cmake_minimum_required(VERSION 3.16)

project(
    cascadia
    VERSION 1.0
    LANGUAGES C CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(SANITIZE "Enable sanitizer (Address, Undefined, Thread...)" OFF)

if(SANITIZE)
    message(STATUS "Sanitizers enabled: ${SANITIZE}")

    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang" OR CMAKE_CXX_COMPILER_ID MATCHES "GNU")
        target_compile_options(cascadia PRIVATE -fsanitize=${SANITIZE} -fno-omit-frame-pointer -g)
        target_link_options(cascadia PRIVATE -fsanitize=${SANITIZE} -fno-omit-frame-pointer -g)
    endif()
endif()


find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network Multimedia)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS source/*.cpp source/*.h network/*.cpp network/*.h common/*.cpp common/*.h)

add_executable(cascadia
    ${SOURCES}
    source/mainwindow.ui
    source/resource.qrc
)


target_link_libraries(cascadia Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network Qt6::Multimedia)
