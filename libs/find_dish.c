#include "include/Ingredients_struct.h"
#include "include/load_ingredients.h"
#include <dirent.h>
#include <stddef.h>
#include <stdio.h>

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
  for (size_t i = 0; i < 10; i++) {
    int dish_amount = load_ingredients(files[i], ingredients_dish, 49);
  }
}
