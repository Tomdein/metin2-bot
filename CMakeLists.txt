cmake_minimum_required(VERSION 3.20)
project(metin2_bot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# if(CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
# add_definitions(-DBUILD_TYPE_RELWITHDEBINFO)
# elseif(CMAKE_BUILD_TYPE STREQUAL "Debug")
# add_definitions(-DBUILD_TYPE_DEBUG)
# elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
# add_definitions(-DBUILD_TYPE_RELEASE)
# endif()

# Add minhook submodule & dll-injector submodule
add_subdirectory(${PROJECT_SOURCE_DIR}/minhook)
add_subdirectory(${PROJECT_SOURCE_DIR}/dll-injector)
add_subdirectory(${PROJECT_SOURCE_DIR}/dll-app)

target_include_directories(metin2_dll_injector PRIVATE ${PROJECT_SOURCE_DIR}/dll-common)
target_include_directories(metin2_dll PRIVATE ${PROJECT_SOURCE_DIR}/dll-common)

# Set the output directory for Visual Studio
set_target_properties(metin2_dll_injector metin2_dll PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib"
    LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin"
)

# Define preprocessor macros for each build configuration
function(set_build_type_definitions target)
    target_compile_definitions(${target} PRIVATE
        $<$<CONFIG:Debug>:BUILD_TYPE_DEBUG>
        $<$<CONFIG:Release>:BUILD_TYPE_RELEASE>
        $<$<CONFIG:RelWithDebInfo>:BUILD_TYPE_RELWITHDEBINFO>
        $<$<CONFIG:MinSizeRel>:BUILD_TYPE_MINSIZEREL>
    )
endfunction()

set_build_type_definitions(metin2_dll)
set_build_type_definitions(metin2_dll_injector)

# Debug generator expressions - uncomment and build target genexdebug to see the output
# add_custom_target(genexdebug COMMAND ${CMAKE_COMMAND} -E echo "$<$<CONFIG:Debug>:BUILD_TYPE_DEBUG>"
# COMMAND ${CMAKE_COMMAND} -E echo "$<$<CONFIG:Release>:BUILD_TYPE_RELEASE>"
# COMMAND ${CMAKE_COMMAND} -E echo "$<$<CONFIG:RelWithDebInfo>:BUILD_TYPE_RELWITHDEBINFO>"
# COMMAND ${CMAKE_COMMAND} -E echo "$<$<CONFIG:MinSizeRel>:BUILD_TYPE_MINSIZEREL>")
set(CMAKE_GENERATOR_PLATFORM Win32)

# # Set 32-bit architecture for both targets
# set_target_properties(metin2_dll metin2_dll_injector PROPERTIES
# COMPILE_OPTIONS "-m32"
# LINK_FLAGS "-m32"
# )
