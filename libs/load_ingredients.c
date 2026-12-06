#include "include/load_ingredients.h"
#include "include/store_ingredients.h"
#include <stdio.h>
#include <string.h>

static int parse_unit(const char *text, enum unit_of_measurement *unit) {

  if (strcmp(text, "TEASPOON") == 0) {
    *unit = TEASPOON;
  } else if (strcmp(text, "TABLESPOON") == 0) {
    *unit = TABLESPOON;
  } else if (strcmp(text, "PIECES") == 0) {
    *unit = PIECES;
  } else if (strcmp(text, "GRAM") == 0) {
    *unit = GRAM;
  } else if (strcmp(text, "MILLILITERS") == 0) {
    *unit = MILLILITERS;
  } else {
    return 0;
  }

  return 1;
}

int load_ingredients(const char *filename, Ingredient_t list[], int max) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    printf("Could not open file \n");
    return 0;
  }

  int count = 0;
  double amount;
  char unit_text[20];
  char name[50];

  while (count < max &&
         fscanf(file, "%lf %[A-Z] %s", &amount, unit_text, name) == 3) {

    enum unit_of_measurement unit;
    int index = find_ingredients(name);

    if (!parse_unit(unit_text, &unit)) {
      printf("Unit invalid %s\n", unit_text);
      continue;
    }

    if (index == -1) {
      printf("Not an ingredient %s\n", name);
      continue;
    }

    strcpy(list[count].name, name);
    list[count].amount = amount;
    list[count].unit_of_measurement = unit;
    list[count].category =
        liste[index].category; // ved ikke om category skal bruges

    count++;
  }

  fclose(file);
  return count;
}
