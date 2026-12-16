cmake_minimum_required(VERSION 3.16)

project(XO_GUI_ VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
    main.cpp
            mainwindow.cpp
            mainwindow.h
            mainwindow.ui

            BoardGame_Framework.h

            Game7.h
            Game7.cpp

            DiamondBoard.h
            DiamondBoard.cpp
            DiamondConsoleUI.h
            DiamondConsoleUI.cpp
            DiamondMinimaxPlayer.h
            DiamondMinimaxPlayer.cpp

            Meomory_XO.h
            Meomory_XO.cpp

            MisereBoard.h
            MisereBoard.cpp
            MisereConsoleUI.h
            MisereConsoleUI.cpp
            MisereMinimaxPlayer.h
            MisereMinimaxPlayer.cpp

            NumericalBoard.h
            NumericalBoard.cpp
            NumericalConsoleUI.h
            NumericalConsoleUI.cpp
            NumericalMinimaxPlayer.h
            NumericalMinimaxPlayer.cpp

            theme.h

           gamecatalog.h
           gamecatalog.cpp
           boardwidget.h
           boardwidget.cpp
           gamepage.h

           gamepage.cpp
           homepage.h
           homepage.cpp

           game7controller.h
           game7controller.cpp

)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(XO_GUI_
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET XO_GUI_ APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(XO_GUI_ SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(XO_GUI_
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(XO_GUI_ PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.XO_GUI_)
endif()
set_target_properties(XO_GUI_ PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS XO_GUI_
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(XO_GUI_)
endif()
