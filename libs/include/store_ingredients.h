#ifndef STORE_INGREDIENT_H_
#define STORE_INGREDIENT_H_

#include "ingredients_struct.h"
/*

eksempel på brug
store_ingredients("ingredients.txt")

*/
extern const int total;

int store_ingredients(void);

int find_ingredients(const char *name);

const char *unit_to_string(enum unit_of_measurement unit);
double store_ingredient(int index, double amount);
int exists(const char *filepath);
void create_fridge(void);
void use_ingredients(const char *dish);

#endif
