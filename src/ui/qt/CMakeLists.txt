set_target_properties(${PROJECT_NAME} PROPERTIES AUTORCC ON)
target_sources(${PROJECT_NAME} PRIVATE
    qt_game_map.cpp qt_ui_factory.cpp qt_ui_obj_rect_adapter.cpp sprites.qrc)
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

# Explicit opt-in build target; keeps normal builds unchanged.
get_target_property(qt_backend_sources ${PROJECT_NAME} SOURCES)
list(REMOVE_ITEM qt_backend_sources main.cpp)
get_target_property(qt_backend_includes ${PROJECT_NAME} INCLUDE_DIRECTORIES)
add_executable(qt_backend_tests EXCLUDE_FROM_ALL tests/backend_tests.cpp ${qt_backend_sources})
set_target_properties(qt_backend_tests PROPERTIES AUTORCC ON)
target_include_directories(qt_backend_tests PRIVATE ${qt_backend_includes})
target_compile_features(qt_backend_tests PRIVATE cxx_std_17)
target_link_libraries(qt_backend_tests Qt${QT_VERSION_MAJOR}::Widgets)
