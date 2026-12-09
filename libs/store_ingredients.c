#include "include/store_ingredients.h"
#include "include/ingredients_struct.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INGREDIENT_LENGTH 50

static const char *unit_names[] = {"TEASPOON", "TABLESPOON", "PIECES", "GRAM",
                                   "MILLILITERS"};

const char *unit_to_string(enum unit_of_measurement unit) {
  return unit_names[unit];
}

int find_ingredients(const char *name) {
  for (int i = 0; i < total; i++) {

    if (strcmp(name, liste[i].name) == 0) {
      return i;
    }
  }

  return -1;
}

int store_ingredients(void) {

  char input[MAX_INGREDIENT_LENGTH];
  double amount;
  int count = 0;

  FILE *file = fopen("fridge.txt", "w");
  if (file == NULL) {
    printf("Could not open file \n");
    return 0;
  }

  printf("What ingredients do you have? (When you are done with all the "
         "ingredients type 'q')\n");

  while (scanf(" %49[^\n]", input) == 1 && strcmp(input, "q") != 0) {

    int index = find_ingredients(input);

    if (index == -1) {
      printf("Not an ingredient %s\n", input);
      continue;
    }

    printf("Enter amount of %s in %s:", liste[index].name,
           unit_to_string(liste[index].unit_of_measurement));

    if (scanf("%lf", &amount) != 1 || amount <= 0) {
      printf("The entered number is not valid\n");
      continue;
    }

    fprintf(file, "%lf %s %s\n", amount,
            unit_to_string(liste[index].unit_of_measurement),
            liste[index].name);
    count++;
  }

  fclose(file);
  return count;
}

double store_ingredient(int index) {
  double amount = 0.0;
  FILE *file = fopen("fridge.txt", "a");
  if (file == NULL) {
    printf("Could not open fridge.txt");
    exit(1);
  }
  if (scanf("%lf", &amount) != 1 || amount <= 0) {
    printf("Error: The entered value is not valid\n");
    exit(1);
  }
  fprintf(file, "%lf %s %s\n", amount,
          unit_to_string(liste[index].unit_of_measurement), liste[index].name);
  fclose(file);
  return amount;
}

int exists(const char *filepath) {
  FILE *file;
  if ((file = fopen(filepath, "r"))) {
    fclose(file);
    return 1;
  }
  return 0;
}

void create_fridge(void) {
  FILE *file = fopen("fridge.txt", "w");
  for (int i = 0; i < total; i++) {
    char *name = liste[i].name;
    const char *unit = unit_to_string(liste[i].unit_of_measurement);
    fprintf(file, "%lf %s %s\n", 0.0, unit, name);
  }
  fclose(file);
}

double store_ingredient_read(int index) {
  double amount = 0.0;
  FILE *file = fopen("fridge.txt", "r+");
  if (file == NULL) {
    fclose(file);
    printf("Error: Failed to open file\n");
    exit(1);
  }
  if (scanf("%lf", &amount) != 1 || amount <= 0) {
    fclose(file);
    printf("Error: The entered value is not valid\n");
    return 0.0;
  }
  double amount_fridge;
  char unit[200];
  char name[200];
  fpos_t position;
  for (int i = 0; i < total; i++) {
    fgetpos(file, &position);
    fscanf(file, "%lf %[a-zA-Z] %s\n", &amount_fridge, unit, name);
    if (strcmp(liste[index].name, name) == 0) {
      fsetpos(file, &position);
      break;
    }
  }
  fprintf(file, "%lf %s %s\n", amount + amount_fridge,
          unit_to_string(liste[index].unit_of_measurement), liste[index].name);
  fclose(file);
  return amount;
}

double remove_ingredient(int index, double amount) {
  FILE *file = fopen("fridge.txt", "r+");
  if (file == NULL) {
    fclose(file);
    printf("Error: Failed to open file\n");
    exit(1);
  }
  double amount_fridge;
  char unit[200];
  char name[200];
  fpos_t position;
  for (int i = 0; i < total; i++) {
    fgetpos(file, &position);
    fscanf(file, "%lf %[a-zA-Z] %s\n", &amount_fridge, unit, name);
    if (strcmp(liste[index].name, name) == 0) {
      fsetpos(file, &position);
      break;
    }
  }
  fprintf(file, "%lf %s %s\n", amount_fridge - amount,
          unit_to_string(liste[index].unit_of_measurement), liste[index].name);
  fclose(file);
  return amount;
}
