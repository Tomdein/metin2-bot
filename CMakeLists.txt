cmake_minimum_required(VERSION 3.20)
project(metin2_bot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add minhook submodule & dll-injector submodule
add_subdirectory(${PROJECT_SOURCE_DIR}/minhook)
add_subdirectory(${PROJECT_SOURCE_DIR}/dll-injector)
add_subdirectory(${PROJECT_SOURCE_DIR}/dll-app)

# Set the output directory for Visual Studio
set_target_properties(metin2_dll metin2_dll_injector PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib"
    LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin"
)

set(CMAKE_GENERATOR_PLATFORM Win32)

# # Set 32-bit architecture for both targets
# set_target_properties(metin2_dll metin2_dll_injector PROPERTIES
# COMPILE_OPTIONS "-m32"
# LINK_FLAGS "-m32"
# )
