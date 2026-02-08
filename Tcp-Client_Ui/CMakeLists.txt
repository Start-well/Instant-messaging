cmake_minimum_required(VERSION 3.19)
project(Tcp-Client_Ui LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network)

qt_standard_project_setup()
set(CMAKE_AUTOUIC ON)
qt_add_executable(Tcp-Client_Ui
    WIN32 MACOSX_BUNDLE
    main.cpp
    client.cpp
    client.h
    client.ui
    jsonhandler.h jsonhandler.cpp
)

target_link_libraries(Tcp-Client_Ui
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
)

include(GNUInstallDirs)

install(TARGETS Tcp-Client_Ui
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Tcp-Client_Ui
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
