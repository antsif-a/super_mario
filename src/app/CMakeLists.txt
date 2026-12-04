target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

if(GAME_TYPE STREQUAL "Qt")
    target_sources(${PROJECT_NAME} PRIVATE qt/qt_app.cpp)
elseif(GAME_TYPE STREQUAL "LinuxConsole")
    target_sources(${PROJECT_NAME} PRIVATE console/linux_console_app.cpp)
elseif(GAME_TYPE STREQUAL "WindowsConsole")
    target_sources(${PROJECT_NAME} PRIVATE windows/windows_console_app.cpp)
endif()
