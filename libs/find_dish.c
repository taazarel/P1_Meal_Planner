#include "include/dish_struct.h"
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

char **match_dish_and_fridge_malloc(char **files, char *directory,
                                    Ingredient_t *ingredients_fridge,
                                    Ingredient_t *ingredients_dish) {
  int fridge_amount =
      load_ingredients("fridge.txt", ingredients_fridge, MAX_INGREDIENTS);
  char **matching_dishes = (char **)malloc(sizeof(char *) * TOTAL_DISHES);
  if (matching_dishes == NULL) {
    free(matching_dishes);
    printf("Error: Could not allocate memory for dishes");
    exit(1);
  }

  size_t index = 0;
  for (size_t i = 0; i < TOTAL_DISHES; i++) {
    size_t total_length = strlen(directory) + strlen(files[i]) + 1;
    char *filepath = (char *)malloc(total_length);
    if (filepath == NULL) {
      free(matching_dishes);
      free(filepath);
      exit(1);
    }
    strcpy(filepath, directory);
    strcat(filepath, files[i]);

    int matches = 0;
    int dish_amount =
        load_ingredients(filepath, ingredients_dish, MAX_INGREDIENTS);
    free(filepath);

    for (size_t j = 0; j < fridge_amount; j++) {
      for (size_t k = 0; k < dish_amount; k++) {
        if (strcmp(ingredients_fridge[j].name, ingredients_dish[k].name) != 0) {
          continue;
        }
        if (ingredients_fridge[j].unit_of_measurement !=
            ingredients_dish[k].unit_of_measurement) {
          continue;
        }
        if (ingredients_fridge[j].amount >= ingredients_dish[k].amount) {
          matches++;
        }
      }
    }
    // printf("Matches: %-10d | Dish Amount: %d\n", matches, dish_amount);
    if (matches >= dish_amount) {
      matching_dishes[index] = files[i];
      index++;
      // printf("Found match number: %zu\n", index);
    }
  }
  return matching_dishes;
}

char *find_dish(void) {
  char *directory = "./dishes/";
  DIR *dir;
  struct dirent *entry;

  dir = opendir(directory);
  if (dir == NULL) {
    closedir(dir);
    return "Error: Could not open dishes directory";
    // Might just want this to exit instead
  }

  char **files = (char **)malloc(sizeof(char *) * TOTAL_DISHES);
  if (files == NULL) {
    closedir(dir);
    free(files);
    return "Error: Could not allocate memory for the filepath array";
    // Might just want this to exit instead
  }

  int dish_count = 0;
  while ((entry = readdir(dir)) != NULL && dish_count < TOTAL_DISHES) {
    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
      continue;
    }

    size_t name_len = strlen(entry->d_name);
    files[dish_count] = (char *)malloc(name_len + 1);
    if (files[dish_count] == NULL) {
      for (int i = 0; i < dish_count; i++)
        free(files[i]);
      free(files);
      closedir(dir);
      return "Error: Could not allocate memory for a filepath";
      // Might just want this to exit instead
    }

    strcpy(files[dish_count], entry->d_name);
    dish_count++;
  }

  closedir(dir);

  Ingredient_t ingredients_fridge[MAX_INGREDIENTS];
  Ingredient_t ingredients_dish[MAX_INGREDIENTS];

  char **matching_dishes = match_dish_and_fridge_malloc(
      files, directory, ingredients_fridge, ingredients_dish);

  if (!matching_dishes) {
    return "Error during dish matching";
  }

  char *result[TOTAL_DISHES];
  int matches = 0;
  for (int i = 0; i < TOTAL_DISHES; i++) {
    if (matching_dishes[i] != NULL) {
      result[matches] = matching_dishes[i];
      matches++;
      // printf("Match %d found\n", matches);
    }
  }

  free(matching_dishes);

  return matches ? result[rand() % matches] : "No matching dishes found";
}
