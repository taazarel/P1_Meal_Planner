#include "include/Ingredients_struct.h"
#include "include/load_ingredients.h"
#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

char *find_dish(void) {
  struct dirent *entry;
  DIR *dir = opendir("../dishes/");
  if (dir == NULL) {
    return "Error: is not a directory";
  }
  char *files[10];
  for (size_t i = 0; i < 10; i++) {
    entry = readdir(dir);
    files[i] = entry->d_name;
  }

  Ingredient_t ingredients_fridge[49];
  Ingredient_t ingredients_dish[49];

  int fridge_amount = load_ingredients("fridge.txt", ingredients_fridge, 49);
  int matches;
  char *matching_dishes[10];
  for (size_t i = 0; i < 10; i++) {
    int dish_amount = load_ingredients(files[i], ingredients_dish, 49);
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
      matching_dishes[i] = files[i];
    }
  }
  return matching_dishes[rand() % 10];
  // return "No match found";
}
