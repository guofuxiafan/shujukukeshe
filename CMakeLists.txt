cmake_minimum_required(VERSION 3.16)

project(groupwork_management VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql Network LinguistTools)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql Network LinguistTools)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h

    db/database.cpp
    db/database.h

    dao/coursedao.cpp
    dao/coursedao.h
    dao/studentdao.cpp
    dao/studentdao.h
    dao/projectdao.cpp
    dao/projectdao.h
    dao/groupdao.cpp
    dao/groupdao.h
    dao/coursestudentdao.cpp
    dao/coursestudentdao.h

    algo/graphtraversal.cpp
    algo/graphtraversal.h
    algo/coursetree.cpp
    algo/coursetree.h
    algo/queries.cpp
    algo/queries.h

    llm/llmprovider.h
    llm/openaiprovider.cpp
    llm/openaiprovider.h
    llm/llmconfigdialog.cpp
    llm/llmconfigdialog.h

    ui/aichatwidget.cpp
    ui/aichatwidget.h
    ui/coursedialog.cpp
    ui/coursedialog.h
    ui/studentdialog.cpp
    ui/studentdialog.h
    ui/groupdialog.cpp
    ui/groupdialog.h
    ui/projectwindow.cpp
    ui/projectwindow.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(groupwork_management
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    if(ANDROID)
        add_library(groupwork_management SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(groupwork_management
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(groupwork_management PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
    Qt${QT_VERSION_MAJOR}::Network
)

target_include_directories(groupwork_management PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.groupwork_management)
endif()
set_target_properties(groupwork_management PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS groupwork_management
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(groupwork_management)
endif()
