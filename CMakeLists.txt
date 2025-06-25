cmake_minimum_required(VERSION 3.20)
project(metin2_dll_inject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(metin2_dll_injector dllinject.cpp)
add_library(metin2_dll_inject SHARED
    dllmain.cpp
    app.cpp
    hooks.cpp
    dinput-helpers.cpp
    keySender.cpp
    rawInputTemplate.cpp

    # Add other source files here
)

# target_include_directories(metin2_dll_inject PRIVATE
# ${PROJECT_SOURCE_DIR}/include
# )

# Set the output directory for Visual Studio
set_target_properties(metin2_dll_inject metin2_dll_injector PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib"
    LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin"
)

# Add minhook submodule
add_subdirectory(${PROJECT_SOURCE_DIR}/minhook)

# Link minhook to your project
target_link_libraries(metin2_dll_inject PRIVATE minhook)

# Add minhook include directory
target_include_directories(metin2_dll_inject PRIVATE
    ${PROJECT_SOURCE_DIR}/minhook/include
)

set(CMAKE_GENERATOR_PLATFORM Win32)

# # Set 32-bit architecture for both targets
# set_target_properties(metin2_dll_inject metin2_dll_injector PROPERTIES
# COMPILE_OPTIONS "-m32"
# LINK_FLAGS "-m32"
# )
