cmake_minimum_required(VERSION 3.19)
project(Tcp-Server LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network Sql)

qt_standard_project_setup()

qt_add_executable(Tcp-Server
    WIN32 MACOSX_BUNDLE
    main.cpp
    server.h server.cpp
    jsonhandler.h jsonhandler.cpp
    dbmanager.h dbmanager.cpp
)

target_link_libraries(Tcp-Server
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
        Qt::Sql
)
target_link_libraries(Tcp-Server PRIVATE Qt6::Core)

include(GNUInstallDirs)

install(TARGETS Tcp-Server
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Tcp-Server
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
