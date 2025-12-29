cmake_minimum_required(VERSION 3.16)
project(MseGlMorphing)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

if(APPLE)
    set(CMAKE_OSX_ARCHITECTURES "arm64" CACHE STRING "Build for ARM64 only" FORCE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.15" CACHE STRING "Minimum macOS version")
    message(STATUS "Building for macOS: arm64")
endif()

find_package(Qt5 COMPONENTS Core Gui OpenGL REQUIRED)
message(STATUS "Qt5 found: ${Qt5_DIR}")

find_package(OpenGL REQUIRED)
message(STATUS "OpenGL found: ${OPENGL_LIBRARIES}")

find_package(GLM QUIET)
if(NOT GLM_FOUND)
    message(STATUS "GLM not found via find_package, using homebrew path")
    if(APPLE)
        include_directories(/opt/homebrew/include)
        include_directories(/usr/local/include)
    endif()
else()
    message(STATUS "GLM found: ${GLM_INCLUDE_DIRS}")
    include_directories(${GLM_INCLUDE_DIRS})
endif()

find_package(GLEW QUIET)

if(GLEW_FOUND)
    message(STATUS "GLEW found via find_package")
    if(GLEW_LIBRARY)
        message(STATUS "GLEW_LIBRARY: ${GLEW_LIBRARY}")
    else()
        find_library(GLEW_LIBRARY_TEMP NAMES GLEW glew
                     PATHS /opt/homebrew/lib /usr/local/lib)
        if(GLEW_LIBRARY_TEMP)
            message(STATUS "Found GLEW library: ${GLEW_LIBRARY_TEMP}")
            set(GLEW_LIBRARY ${GLEW_LIBRARY_TEMP})
        endif()
    endif()
endif()

if(NOT GLEW_LIBRARY OR GLEW_LIBRARY STREQUAL "GLEW_LIBRARY-NOTFOUND")
    message(STATUS "GLEW_LIBRARY not found, searching manually...")

    find_library(GLEW_LIBRARY NAMES GLEW glew
        PATHS /opt/homebrew/lib /usr/local/lib /usr/lib /usr/lib64
        NO_DEFAULT_PATH)

    if(NOT GLEW_LIBRARY)
        find_library(GLEW_LIBRARY NAMES GLEW glew)
    endif()

    find_path(GLEW_INCLUDE_DIR GL/glew.h
        PATHS /opt/homebrew/include /usr/local/include /usr/include
        NO_DEFAULT_PATH)

    if(NOT GLEW_INCLUDE_DIR)
        find_path(GLEW_INCLUDE_DIR GL/glew.h)
    endif()

    if(GLEW_LIBRARY AND GLEW_INCLUDE_DIR)
        message(STATUS "GLEW found manually:")
        message(STATUS "  Library: ${GLEW_LIBRARY}")
        message(STATUS "  Include: ${GLEW_INCLUDE_DIR}")
    else()
        message(FATAL_ERROR "GLEW not found! Please install: brew install glew")
    endif()
endif()

if(NOT GLEW_INCLUDE_DIRS)
    if(GLEW_INCLUDE_DIR)
        set(GLEW_INCLUDE_DIRS ${GLEW_INCLUDE_DIR})
    else()
        set(GLEW_INCLUDE_DIRS /opt/homebrew/include /usr/local/include)
    endif()
endif()

message(STATUS "GLEW configuration:")
message(STATUS "  GLEW_LIBRARY: ${GLEW_LIBRARY}")
message(STATUS "  GLEW_INCLUDE_DIRS: ${GLEW_INCLUDE_DIRS}")

include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${GLEW_INCLUDE_DIRS})
include_directories(/opt/homebrew/include)
include_directories(/usr/local/include)

set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/window.cpp
    src/window.h
    src/renderer.cpp
    src/renderer.h
    src/camera.cpp
    src/camera.h
    src/light.cpp
    src/light.h
    src/shader.cpp
    src/shader.h
    src/model.cpp
    src/model.h
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME}
    Qt5::Core
    Qt5::Gui
    Qt5::OpenGL
    OpenGL::GL
    ${GLEW_LIBRARY}
)

if(CMAKE_CONFIGURATION_TYPES)
    set(OUTPUT_DIR "$<CONFIG>")
else()
    set(OUTPUT_DIR ".")
endif()

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/${OUTPUT_DIR}/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/shaders"
    "${CMAKE_BINARY_DIR}/${OUTPUT_DIR}/shaders"
    COMMENT "Copying shaders to output directory..."
)

if(APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE ON
        MACOSX_BUNDLE_EXECUTABLE_NAME ${PROJECT_NAME}
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.mse.glmorphing"
        MACOSX_BUNDLE_BUNDLE_NAME "MseGlMorphing"
        MACOSX_BUNDLE_BUNDLE_VERSION "1.0"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
    )
endif()

if(MSVC)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>"
    )
endif()

message(STATUS "════════════════════════════════════════════════════")
message(STATUS "Build Configuration:")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Qt5: ${Qt5_DIR}")
message(STATUS "  OpenGL: ${OPENGL_LIBRARIES}")
message(STATUS "  GLEW: ${GLEW_LIBRARY}")
message(STATUS "════════════════════════════════════════════════════")
