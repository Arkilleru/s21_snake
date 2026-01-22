find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Multimedia)
set_source_files_properties(views/simple_main_window.cpp PROPERTIES SKIP_AUTOMOC TRUE)

set(SOURCES
    main.cpp
    controllers/game_controller.cpp
    models/game_model.cpp
    views/main_window.cpp
    views/game_field_widget.cpp
    views/splash_screen.cpp
)

set(HEADERS
    controllers/game_controller.h
    models/game_model.h
    views/main_window.h
    views/game_field_widget.h
    views/splash_screen.h
)

set(RESOURCES
    resources.qrc
)


if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(${PROJECT_NAME}
        MANUAL_FINALIZATION
        ${SOURCES}
        ${HEADERS}
        ${RESOURCES}
    )
else()
    add_executable(${PROJECT_NAME}
        ${SOURCES}
        ${HEADERS}
        ${RESOURCES}
    )
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Multimedia
    core
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
    OUTPUT_NAME "brick_game"
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(${PROJECT_NAME})
endif()
