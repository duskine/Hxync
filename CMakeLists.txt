cmake_minimum_required(VERSION 3.21.1)
project(hxync VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick Gui QuickControls2 5Compat)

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
    Qt6::5Compat
)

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
