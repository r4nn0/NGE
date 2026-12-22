
cmake_minimum_required(VERSION 3.16)
project(NGE LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(NGE_STATIC "Statically link the executable" ON)

# Default to Release
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS_RELEASE "-O2")

# Detect architecture
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(BITS 64)
else()
    set(BITS 32)
endif()

# Source files
file(GLOB SRC_FILES CONFIGURE_DEPENDS
    *.cpp
    Audio/*.cpp
    Core/*.cpp
    Graphics/*.cpp
    Graphics/Renderers/*.cpp
    Networking/*.cpp
    Util/*.cpp
)

add_executable(NGE ${SRC_FILES})

# Include directories
target_include_directories(NGE PRIVATE
    include
    .
)

# Library directories
target_link_directories(NGE PRIVATE
    "${PROJECT_SOURCE_DIR}/lib"
    #"${PROJECT_SOURCE_DIR}/Mingw/lib"
)
if(NGE_STATIC)
    target_compile_definitions(NGE PRIVATE
        GLEW_STATIC
        AL_LIBTYPE_STATIC
    )
endif()


target_compile_options(NGE PRIVATE
    -Wall
)

# Static / dynamic executable linking
if(NGE_STATIC)
    target_link_options(NGE PRIVATE -static)
endif()

# Strip symbols in Release
target_link_options(NGE PRIVATE
    $<$<CONFIG:Release>:-s>
)

# Libraries
target_link_libraries(NGE PRIVATE
    tess${BITS}
    freetype${BITS}
    openal${BITS}
    glew${BITS}
    glfw${BITS}

    # Windows system libraries
    avrt
    glu32
    gdi32
    winmm
    opengl32
    ws2_32
)

# Output configuration
if(NGE_STATIC)
    set_target_properties(NGE PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}"
        OUTPUT_NAME_RELEASE NGE${BITS}-static-rel
        OUTPUT_NAME_DEBUG NGE${BITS}-static-dbg
    )
else()
    set_target_properties(NGE PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}"
        OUTPUT_NAME_RELEASE NGE${BITS}-rel
        OUTPUT_NAME_DEBUG NGE${BITS}-dbg
    )
endif()

# Run target
add_custom_target(run
    COMMAND $<TARGET_FILE:NGE>
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    USES_TERMINAL
)
