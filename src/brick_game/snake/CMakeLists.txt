set(SOURCES
    snake_game.cpp
    finite_state_machine.cpp
    game_objects.cpp
)

set(HEADERS
    snake_game.h
    finite_state_machine.h
    game_objects.h
)

add_library(core STATIC ${SOURCES} ${HEADERS})
