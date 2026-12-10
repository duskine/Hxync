cmake_minimum_required(VERSION 3.21.1)
project(hxync VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick Gui QuickControls2)
find_package(Qt6 QUIET COMPONENTS 5Compat ShaderTools)

qt_standard_project_setup()

qt_policy(SET QTP0001 NEW)
qt_policy(SET QTP0002 NEW)
qt_policy(SET QTP0004 NEW)

qt_add_executable(hxync
    src/main.cpp
)

qt_add_qml_module(hxync
    URI Hxync
    VERSION 0.1
    QML_FILES
        qml/Main.qml
)

target_link_libraries(hxync PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::Gui
    Qt6::QuickControls2
)

if(TARGET Qt6::5Compat)
    target_link_libraries(hxync PRIVATE Qt6::5Compat)
    message(STATUS "Qt6::5Compat found, linking graphical effects")
else()
    message(WARNING "Qt6::5Compat NOT found. CRT effects will not work at runtime. Add 'qt5compat' to install-qt-action modules.")
endif()

set_property(TARGET hxync PROPERTY
    QT_ANDROID_PACKAGE_SOURCE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/android"
)

set_property(TARGET hxync PROPERTY QT_ANDROID_PACKAGE_NAME "org.hxync")

if(ANDROID)
    set_property(TARGET hxync APPEND PROPERTY
        QT_QML_IMPORT_PATH
        "${CMAKE_CURRENT_SOURCE_DIR}/qmltermwidget/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/cool-retro-term/qml"
    )
endif()
