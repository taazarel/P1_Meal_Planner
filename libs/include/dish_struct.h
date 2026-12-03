#ifndef DISH_H_
#define DISH_H_
#include "ingredients_struct.h"

typedef struct cooking_flags {
  int vegan;
  int vegetarian;
  int muslim;
  int hindu;
  int lactose_intolerant;
  int gluten_intolerant;
  int kosher;
  int pescetarian;

} cooking_flags_t; // change this to not have _t in it

typedef struct dish {
  char *name;
  char *file_path;
  int servings;
  int cooking_time_minutes;

  cooking_flags_t *flags;
  Ingredient_t ingredients[];

} dish_t; // change this to not have _t in it

#endif
