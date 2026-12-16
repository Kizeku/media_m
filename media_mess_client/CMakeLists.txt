cmake_minimum_required(VERSION 3.16)

project(media_mess_client VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Network Multimedia)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appmedia_mess_client
    main.cpp
)

qt_add_qml_module(appmedia_mess_client
    URI media_mess_client
    QML_FILES
        Main.qml
        SOURCES udp_multimedia_work.h udp_multimedia_work.cpp
        SOURCES tcp_info_work.h tcp_info_work.cpp
        SOURCES mic_work_client.h mic_work_client.cpp
        SOURCES global_var.h global_var.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appmedia_mess_client PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appmedia_mess_client
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appmedia_mess_client
    PRIVATE Qt6::Quick Qt6::Network Qt6::Multimedia
)

install(TARGETS appmedia_mess_client
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
