
cmake_minimum_required(VERSION 3.16)

project(ComputerClub_1 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Sql)

qt_standard_project_setup(REQUIRES 6.10)

# Content of downloaded design from Figma to Qt or similar
if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

qt_add_executable(appComputerClub_1
    main.cpp
)

qt_add_qml_module(appComputerClub_1
    URI ComputerClub_1
    QML_FILES
        Main.qml

    SOURCES
        user.h
        user.cpp
        computer.h
        computer.cpp
        rate.h
        rate.cpp
        booking.h
        booking.cpp
        session.h
        session.cpp
        bookingmanager.h
        bookingmanager.cpp
        ratestrategy.h
        ratestrategy.cpp
        standardratestrategy.h
        standardratestrategy.cpp
        nightratestrategy.h
        nightratestrategy.cpp
        ratecalculator.h
        ratecalculator.cpp
        sessionobserver.h
        sessionobserver.cpp
        sessionmonitor.h
        sessionmonitor.cpp
        sessionsubject.h
        sessionsubject.cpp
        statisticsmonitor.h
        statisticsmonitor.cpp
        databasemanager.h
        databasemanager.cpp
        usermanager.h
        usermanager.cpp
        SOURCES computermanager.h computermanager.cpp
        SOURCES ratemanager.h ratemanager.cpp
        SOURCES sessionmanager.h sessionmanager.cpp
        SOURCES reportmanager.h reportmanager.cpp
        SOURCES bookingvalidator.h bookingvalidator.cpp
        SOURCES authenticationmanager.h authenticationmanager.cpp
        SOURCES appcontroller.h appcontroller.cpp
)

# Application properties
set_target_properties(appComputerClub_1 PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# Link Qt modules
target_link_libraries(appComputerClub_1
    PRIVATE
        Qt6::Quick
        Qt6::Sql
)

install(TARGETS appComputerClub_1
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
