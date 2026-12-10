cmake_minimum_required(VERSION 3.21.1)

project(hxync VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick Gui)

qt_standard_project_setup()

qt_add_executable(hxync
    src/main.cpp
    # Add your other C++ files here
)

# Link your C++ code to the Rust library (example name: hxync_core)
# target_link_libraries(hxync PRIVATE hxync_core)

qt_add_qml_module(hxync
    URI Hxync
    VERSION 0.1
    QML_FILES
        qml/Main.qml
)

# --- CRITICAL: Point to your custom android/ directory ---
set_property(TARGET hxync APPEND PROPERTY
    QT_ANDROID_PACKAGE_SOURCE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/android"
)

# Optional: Set package name and other Android properties
set_property(TARGET hxync PROPERTY QT_ANDROID_PACKAGE_NAME "org.hxync")