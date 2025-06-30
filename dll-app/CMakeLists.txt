add_library(metin2_dll SHARED
    dllmain.cpp
    app.cpp
    hooks.cpp
    dinput-helpers.cpp
    keySender.cpp
    rawInputTemplate.cpp

    # Add other source files here
)

# Link minhook to your project
target_link_libraries(metin2_dll PRIVATE minhook)

target_include_directories(metin2_dll PRIVATE
    ${PROJECT_SOURCE_DIR}/minhook/include

    # ${PROJECT_SOURCE_DIR}/include
)