cmake_minimum_required(VERSION 3.21.1)

project(hxync VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick Gui)

qt_standard_project_setup()

# Suppress Qt6 CMake policy warnings
qt_policy(SET QTP0001 NEW)
qt_policy(SET QTP0002 NEW)
qt_policy(SET QTP0004 NEW)

qt_add_executable(hxync
    src/main.cpp
)

# Link the required Qt modules
target_link_libraries(hxync PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::Gui
)

# Point to your custom Android template
set_property(TARGET hxync PROPERTY
    QT_ANDROID_PACKAGE_SOURCE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/android"
)

# Set the Android package name
set_property(TARGET hxync PROPERTY QT_ANDROID_PACKAGE_NAME "org.hxync")