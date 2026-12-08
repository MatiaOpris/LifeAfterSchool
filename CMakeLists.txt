cmake_minimum_required(VERSION 3.16)
project(LifeAfterSchool LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Gui)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Gui)

add_executable(LifeAfterSchool
    main.cpp
    domain/event.cpp
    domain/event.h
    domain/eventValidator.h
    domain/exceptions.h
    repository/eventRepository.cpp
    repository/eventRepository.h
    repository/fileHandler.h
    repository/userRepository.cpp
    repository/userRepository.h
    service/actionUndo.h
    service/services.cpp
    service/services.h
    tests/tests.cpp
    tests/tests.h
    gui/adminWindow.cpp
    gui/adminWindow.h
    gui/adminWindow.ui
    gui/chartWindow.cpp
    gui/chartWindow.h
    gui/chartWindow.ui
    gui/linkDelegate.cpp
    gui/linkDelegate.h
    gui/mainWindow.cpp
    gui/mainWindow.h
    gui/mainWindow.ui
    gui/userEventsModel.cpp
    gui/userEventsModel.h
    gui/userListWindow.cpp
    gui/userListWindow.h
    gui/userListWindow.ui
    gui/userWindow.cpp
    gui/userWindow.h
    gui/userWindow.ui
)

target_link_libraries(LifeAfterSchool PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Gui
)

configure_file(${CMAKE_SOURCE_DIR}/repository.txt ${CMAKE_BINARY_DIR}/repository.txt COPYONLY)
