#include "include/ingredients_struct.h"
#include "include/load_ingredients.h"
#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_DISHES 10
#define MAX_INGREDIENTS 50
#define ARRAY_SIZE(array) (sizeof(array) / sizeof(array[0]))

char **match_dish_and_fridge_malloc(char *files[TOTAL_DISHES], char *directory,
                                    Ingredient_t *ingredients_fridge,
                                    Ingredient_t *ingredients_dish) {
  int fridge_amount =
      load_ingredients("fridge.txt", ingredients_fridge, MAX_INGREDIENTS);
  char **matching_dishes = (char **)malloc(sizeof(char[50]) * TOTAL_DISHES);
  for (size_t i = 0; i < TOTAL_DISHES; i++) {
    char *filepath = directory;
    filepath = strcat(filepath, files[i]);
    int matches = 0;
    int dish_amount =
        load_ingredients(filepath, ingredients_dish, MAX_INGREDIENTS);
    for (size_t j = 0; j < fridge_amount; j++) {
      for (size_t k = 0; k < dish_amount; k++) {
        if (ingredients_fridge[j].name == ingredients_dish[k].name) {
          if (ingredients_fridge[j].unit_of_measurement !=
              ingredients_dish[k].unit_of_measurement) {
            exit(1);
          }
          if (ingredients_fridge[j].amount >= ingredients_dish[k].amount) {
            matches++;
          }
        }
      }
    }
    if (matches == dish_amount) {
      matching_dishes[i] = files[i];
    }
  }
  return matching_dishes;
}

char *find_dish(void) {
  char *directory = "/home/celestia/Projects/P1_Meal_Planner/dishes/";
  struct dirent *entry;
  DIR *dir = opendir(directory);
  if (dir == NULL) {
    return "Error: is not a directory";
  }
  char *files[TOTAL_DISHES];
  for (size_t i = 0; i < TOTAL_DISHES; i++) {
    entry = readdir(dir);
    files[i] = entry->d_name;
  }

  Ingredient_t ingredients_fridge[MAX_INGREDIENTS];
  Ingredient_t ingredients_dish[MAX_INGREDIENTS];
  char **matching_dishes = match_dish_and_fridge_malloc(
      files, directory, ingredients_fridge, ingredients_dish);

  return matching_dishes[rand() % ARRAY_SIZE(matching_dishes)];
}
