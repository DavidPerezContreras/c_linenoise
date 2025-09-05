cmake_minimum_required(VERSION 3.10)

project(hello_world VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

include(CTest)
enable_testing()

add_executable(${PROJECT_NAME} main.c)

include(FetchContent)

FetchContent_Declare(
  linenoise-ng
  GIT_REPOSITORY https://github.com/arangodb/linenoise-ng.git
  GIT_TAG master
)
FetchContent_MakeAvailable(linenoise-ng)

# Link linenoise-ng via its CMake target
target_link_libraries(${PROJECT_NAME} PRIVATE linenoise)
target_include_directories(${PROJECT_NAME} PRIVATE ${linenoise-ng_SOURCE_DIR}/include)

# Enable sanitizers or runtime checks based on compiler
if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
    message(STATUS "Clang/GCC detected — enabling AddressSanitizer")
    target_compile_options(${PROJECT_NAME} PRIVATE -fsanitize=address -g)
    target_link_options(${PROJECT_NAME} PRIVATE -fsanitize=address)
elseif(MSVC)
    message(STATUS "MSVC detected — enabling runtime checks")
    target_compile_options(${PROJECT_NAME} PRIVATE /Zi /Od /RTC1)
    target_link_options(${PROJECT_NAME} PRIVATE /DEBUG)
endif()
