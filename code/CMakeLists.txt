cmake_minimum_required(VERSION 3.16)

project(ROCsim VERSION 0.1 LANGUAGES CXX)

# Tell CMake to use newer policy behavior, satisfying googletest
cmake_policy(VERSION 3.16)
set(CMAKE_POLICY_VERSION_MINIMUM 3.16)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Option to force-enable HIP from CMake (useful for enabling in Qt Creator code model)
option(ENABLE_HIP "Force-enable HIP support even if hipcc wasn't auto-detected" OFF)

# Enable Qt automation
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/dea0216d0c6bc5e63cf5f6c8651cd268668032ec.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

# Prevent GoogleTest from overriding your compiler flags
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# --- Test executable ---
add_executable(ROCsim_tests
    particleWidgetTest.cpp
    springTest.cpp
)

target_include_directories(ROCsim_tests
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ROCsim_tests
    PRIVATE
    gtest_main
    Qt6::Widgets
    Qt6::OpenGLWidgets
    Qt6::Multimedia
)

# Automatically register tests with CTest
include(GoogleTest)
gtest_discover_tests(ROCsim_tests)

# add_library(my_lib src/my_lib.)
# target_include_directories(my_lib PUBLIC src)

# Detect HIP availability
if(UNIX AND EXISTS /opt/rocm/bin/hipcc)
    set(HIP_AVAILABLE TRUE)
    set(CMAKE_CXX_COMPILER /opt/rocm/bin/hipcc)
    message(STATUS "HIP detected - GPU acceleration enabled")
else()
    set(HIP_AVAILABLE FALSE)
    message(STATUS "HIP not found - building without GPU support")
endif()

# Find Qt6
find_package(QT NAMES Qt6 REQUIRED COMPONENTS Widgets LinguistTools OpenGLWidgets Multimedia)
find_package(Qt6 REQUIRED COMPONENTS Widgets LinguistTools OpenGLWidgets Core Multimedia)

# Translation files
set(TS_FILES ROCsim_en_CA.ts)

# Project sources
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    triangleglwidget.h
    triangleglwidget.cpp
    openglwidget.h
    openglwidget.cpp
    particlesglwidget.h
    particlesglwidget.cpp
    globals.cpp
    globals.h
    newsimulation.h
    newsimulation.cpp
    newsimulation.ui
    particlekernel.cpp
    particlekernel.h
    simulationfacade.h
    simulationfacade.cpp
    homescreen.h
    homescreen.cpp
    homescreen.ui
    simulation.h
)

# Conditionally add HIP sources
if(HIP_AVAILABLE)
    list(APPEND PROJECT_SOURCES
        particlekernel.h particlekernel.cpp
    )
endif()

# STYLESHEET CONFIGURATION (Work in progress -Jacob)
configure_file(${CMAKE_SOURCE_DIR}/style.qss ${CMAKE_BINARY_DIR}/style.qss COPYONLY)

# Compile Qt resources
qt_add_resources(RESOURCES_RCC
    resources.qrc
)

# Add executable
qt_add_executable(ROCsim
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
    ${RESOURCES_RCC}
    style.qss
    springmassglwidget.cpp springmassglwidget.h
    # ROCsim_icon.rc
)

# Translations
qt_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})

# Link Qt libraries
target_link_libraries(ROCsim PRIVATE
    Qt6::Widgets
    Qt6::OpenGLWidgets
    Qt6::Multimedia
)

# Platform-specific OpenGL linking
if(UNIX AND NOT APPLE)
    # Linux/WSL - use standard OpenGL
    find_package(OpenGL REQUIRED)
    target_link_libraries(ROCsim PRIVATE OpenGL::GL)
elseif(APPLE)
    # macOS
    find_package(OpenGL REQUIRED)
    target_link_libraries(ROCsim PRIVATE OpenGL::GL)
elseif(WIN32)
    # Native Windows only
    target_link_libraries(ROCsim PRIVATE opengl32)
endif()

# HIP macro
if(HIP_AVAILABLE)
    target_compile_definitions(ROCsim PRIVATE HIP_ENABLED)
endif()

# macOS / Windows bundle properties
## For older Qt versions (< 6.1.0) set an explicit bundle identifier property.
## Use the unexpanded `QT_VERSION` token in the if() call so CMake parses it safely.
if (QT_VERSION VERSION_LESS "6.1.0")
    set_target_properties(ROCsim PROPERTIES MACOSX_BUNDLE_GUI_IDENTIFIER "com.example.ROCsim")
endif()

# Common target properties
set_target_properties(ROCsim PROPERTIES
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}"
        MACOSX_BUNDLE TRUE
        WIN32_EXECUTABLE TRUE
)

# Install rules
include(GNUInstallDirs)
install(TARGETS ROCsim
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Finalize Qt executable
if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(ROCsim)
endif()
