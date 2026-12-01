add_executable(dish_test_exe dish_test.c)
target_link_libraries(dish_test_exe dish_struct)

add_executable(config_test_exe config_test.c)
target_link_libraries(config_test_exe config)

add_executable(mealplanner main.c)
target_link_libraries(mealplanner menu config dish_struct ingredients_struct)