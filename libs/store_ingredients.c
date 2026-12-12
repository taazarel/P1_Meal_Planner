#include "include/store_ingredients.h"
#include "include/ingredients_struct.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INGREDIENT_LENGTH 50
#define FILENAME_SIZE 128
#define MAX_LINE_LENGTH 256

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

void replace_line(int replace_line, char *replacement) {
  FILE *original, *temp;
  char original_filename[FILENAME_SIZE];
  char temp_filename[FILENAME_SIZE];
  char buffer[MAX_LINE_LENGTH];

  strcpy(original_filename, "fridge.txt");
  strcpy(temp_filename, "temp__");
  strcat(temp_filename, original_filename);

  original = fopen(original_filename, "r");
  temp = fopen(temp_filename, "w");
  if (original == NULL || temp == NULL) {
    fclose(original);
    fclose(temp);
    printf("Error: Could not open file(s)\n");
    exit(1);
  }

  int keep_reading = 1;
  int current_line = 1;
  do {
    fgets(buffer, MAX_LINE_LENGTH, original);
    if (feof(original))
      keep_reading = 0;
    else if (current_line == replace_line) {
      fputs(replacement, temp);
    } else {
      fputs(buffer, temp);
    }
    current_line++;
  } while (keep_reading);

  fclose(original);
  fclose(temp);
  remove(original_filename);
  rename(temp_filename, original_filename);
}

double store_ingredient(int index, double amount) {
  FILE *file = fopen("fridge.txt", "r");
  if (file == NULL) {
    fclose(file);
    printf("Error: Failed to open file\n");
    exit(1);
  }
  double amount_fridge;
  char unit[50];
  char name[50];
  char replacement_line[MAX_LINE_LENGTH];
  for (int i = 0; i < total; i++) {
    fscanf(file, "%lf %[a-zA-Z] %s\n", &amount_fridge, unit, name);
    if (strcmp(liste[index].name, name) == 0) {
      break;
    }
  }
  char total_amount[64];
  sprintf(total_amount, "%lf", amount_fridge + amount);
  strcpy(replacement_line, total_amount);
  strcat(replacement_line, " ");
  strcat(replacement_line, unit);
  strcat(replacement_line, " ");
  strcat(replacement_line, name);
  strcat(replacement_line, "\n");
  fclose(file);
  replace_line(index + 1, replacement_line);
  return amount_fridge + amount;
}

double remove_ingredient(int index, double amount) {
  FILE *file = fopen("fridge.txt", "r");
  if (file == NULL) {
    fclose(file);
    printf("Error: Failed to open file\n");
    exit(1);
  }
  double amount_fridge;
  char unit[50];
  char name[50];
  char replacement_line[MAX_LINE_LENGTH];
  for (int i = 0; i < total; i++) {
    fscanf(file, "%lf %[a-zA-Z] %s\n", &amount_fridge, unit, name);
    if (strcmp(liste[index].name, name) == 0) {
      break;
    }
  }
  char total_amount[64];
  sprintf(total_amount, "%lf", amount_fridge - amount);
  strcpy(replacement_line, total_amount);
  strcat(replacement_line, " ");
  strcat(replacement_line, unit);
  strcat(replacement_line, " ");
  strcat(replacement_line, name);
  strcat(replacement_line, "\n");
  fclose(file);
  replace_line(index + 1, replacement_line);
  return amount_fridge - amount;
}

void use_ingredients(const char *dish) {
  const char *directory = "./dishes/";
  size_t total_len = strlen(directory) + strlen(dish) + 1;
  char *filepath = (char *)malloc(total_len);
  strcpy(filepath, directory);
  strcat(filepath, dish);
  FILE *file = fopen(filepath, "r");
  if (file == NULL) {
    return;
  }
  free(filepath);

  char unit[50];
  char name[50];
  double amount = 0;
  while (fscanf(file, "%lf %[a-zA-Z] %s", &amount, unit, name) == 3) {
    int index = find_ingredients(name);
    remove_ingredient(index, amount);
  }
  fclose(file);
}
