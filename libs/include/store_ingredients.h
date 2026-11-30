#ifndef STORE_INGREDIENT_H_
#define STORE_INGREDIENT_H_

#include "Ingredients_struct.h"
/*

eksempel på brug
store_ingredients("ingredients.txt") 

*/
extern const int total;


int store_ingredients(const char *filename);

int find_ingredients(const char *name);

const char *unit_to_string(enum unit_of_measurement unit);

#endif