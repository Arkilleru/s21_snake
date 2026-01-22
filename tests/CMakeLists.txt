add_executable(test-runner
    fsm_test.cpp
    snake_game_test.cpp
)

target_link_libraries(test-runner
    core
    GTest::gtest
    GTest::gtest_main
)

add_custom_target(run-tests
    COMMAND test-runner
    DEPENDS test-runner
)