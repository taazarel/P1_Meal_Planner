#include "include/ingredients_struct.h"
#include "include/load_ingredients.h"
#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOTAL_DISHES 10
#define MAX_INGREDIENTS 50

char *find_dish(void) {
  struct dirent *entry;
  DIR *dir = opendir("../dishes/");
  if (dir == NULL) {
    return "Error: is not a directory";
  }
  char *files[10];
  for (size_t i = 0; i < TOTAL_DISHES; i++) {
    entry = readdir(dir);
    files[i] = entry->d_name;
  }

  Ingredient_t ingredients_fridge[MAX_INGREDIENTS];
  Ingredient_t ingredients_dish[MAX_INGREDIENTS];

  int fridge_amount =
      load_ingredients("fridge.txt", ingredients_fridge, MAX_INGREDIENTS);
  char *matching_dishes[TOTAL_DISHES];
  for (size_t i = 0; i < TOTAL_DISHES; i++) {
    int matches = 0;
    int dish_amount =
        load_ingredients(files[i], ingredients_dish, MAX_INGREDIENTS);
    for (size_t j = 0; j < fridge_amount; j++) {
      for (size_t k = 0; k < dish_amount; k++) {
        if (ingredients_fridge[j].name == ingredients_dish[k].name) {
          if (ingredients_fridge[j].unit_of_measurement !=
              ingredients_dish[k].unit_of_measurement) {
            return "Error: wrong unit of measurement detected";
          }
          if (ingredients_fridge[j].amount >= ingredients_dish[k].amount) {
            matches++;
          }
        }
      }
    }
    if (matches == dish_amount) {
      // matching_dishes[i] = files[i];
      return files[i];
    }
  }
  // return matching_dishes[rand() % TOTAL_DISHES];
  return "No match found";
}
