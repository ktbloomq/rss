cmake_minimum_required(VERSION 3.16)
project(rss VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6 components
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network OpenGLWidgets)

qt_standard_project_setup()

# Find libmpv
find_package(PkgConfig REQUIRED)
pkg_check_modules(MPV REQUIRED mpv)

qt_add_executable(rss WIN32 MACOSX_BUNDLE
    articlewidget.cpp articlewidget.h articlewidget.ui
    main.cpp
    mainwindow.cpp mainwindow.h mainwindow.ui
    post.cpp post.h
    postwidget.cpp postwidget.h postwidget.ui
)

target_include_directories(rss PRIVATE ${MPV_INCLUDE_DIRS})
target_link_libraries(rss PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Widgets
    Qt6::OpenGLWidgets
    ${MPV_LIBRARIES}
)

# Installation
install(TARGETS rss
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_generate_deploy_app_script(
    TARGET rss
    FILENAME_VARIABLE deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
