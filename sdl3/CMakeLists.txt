cmake_minimum_required(VERSION 3.28)

message(STATUS "#### Working on SDL3 build... ####")

# Define your project
project(SDL3Game VERSION 1.0 LANGUAGES CXX)

# --- Fetch SDL3 ---
include(FetchContent)
message(STATUS "Fetching SDL3 dependency")

FetchContent_Declare(
  SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG        main  # You can replace 'main' with a specific version tag like 'release-3.2.0'
)

# Disable SDL3 tests and examples to speed up your build
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL3)


message(STATUS "Setting up SDL3...")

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

# Link SDL3
# SDL3 provides a namespaced target: SDL3::SDL3 (for shared) or SDL3::SDL3-static
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)

# Ensure the C++ standard is set
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)

# Embedded files
b_embed(${PROJECT_NAME} "../common/assets/EMprint-Regular.ttf")
b_embed(${PROJECT_NAME} "../common/assets/misu.png")

message(STATUS "#### End of SDL3 build ####")