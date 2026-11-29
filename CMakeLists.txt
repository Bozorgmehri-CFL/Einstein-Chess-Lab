
cmake_minimum_required(VERSION 3.16)

project(EinsteinChess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(EinsteinChessLab
    BoardWidget.cpp
    BoardWidget.h
    EinsteinBoard.cpp
    EinsteinBoard.h
    EinsteinGame.cpp
    EinsteinGame.h
    EinsteinPiece.cpp
    EinsteinPiece.h
    main.cpp
    MainWindow.cpp
    MainWindow.h
    resources.qrc
)

target_link_libraries(EinsteinChessLab PRIVATE
    Qt6::Widgets
)

# Keep the build executable runnable when launched from Explorer or a terminal.
if(WIN32)
    add_custom_command(TARGET EinsteinChessLab POST_BUILD
        COMMAND "$<TARGET_FILE:Qt6::windeployqt>"
                --qtpaths "$<TARGET_FILE:Qt6::qtpaths>"
                --compiler-runtime
                "$<TARGET_FILE:EinsteinChessLab>"
        COMMENT "Deploying Qt and MinGW runtime beside EinsteinChessLab.exe"
        VERBATIM
    )
endif()
