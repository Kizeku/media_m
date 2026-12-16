cmake_minimum_required(VERSION 3.16)

project(media_mess VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)
find_package(Qt6 REQUIRED COMPONENTS Network)
qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appmedia_mess
    main.cpp
)

qt_add_qml_module(appmedia_mess
    URI media_mess
    QML_FILES
        Main.qml
        SOURCES udp_work.h udp_work.cpp
        SOURCES tcp_inf_work.h tcp_inf_work.cpp
        SOURCES client_base_work.h client_base_work.cpp
        SOURCES global_var.h global_var.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appmedia_mess PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appmedia_mess
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appmedia_mess
    PRIVATE Qt6::Quick Qt6::Network
)

install(TARGETS appmedia_mess
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
