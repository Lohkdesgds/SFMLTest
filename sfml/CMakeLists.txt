cmake_minimum_required(VERSION 3.28)

message(STATUS "#### Working on SFML build... ####")

project(SFMLGame VERSION 1.0)

include(FetchContent)
message(STATUS "Fetching SFML dependency")

FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.1
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

message(STATUS "Setting up SFML...")


set(SFML_STATIC_LIBRARIES TRUE)

file(GLOB_RECURSE MAIN_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    main.cpp
)

add_executable(
    ${PROJECT_NAME} WIN32
    ${MAIN_SRCS}
    ${COMMON_SRCS}
)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
#    ${CMAKE_CURRENT_SOURCE_DIR}/impl
    ${DEPS_INCLUDES}
#    ${CURL_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PUBLIC
#    ${CURL_LIBRARIES}
    SFML::Audio
    SFML::Graphics
    SFML::Network
    SFML::System
    SFML::Window    
)

# Embedded files
b_embed(${PROJECT_NAME} "../common/assets/EMprint-Regular.ttf")
b_embed(${PROJECT_NAME} "../common/assets/misu.png")

message(STATUS "#### End of SFML build ####")