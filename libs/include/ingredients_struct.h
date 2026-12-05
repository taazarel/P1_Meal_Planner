#ifndef INGREDIENT_H_
#define INGREDIENT_H_
#define MAX_CATEGORIES 8

enum category {
  VEGETABLE,
  PASTA,
  PLANT_BASED,
  DAIRY_PRODUCT,
  SNACKS,
  MEAT,
  EGG_PRODUCT,
  BREAD,
  NUT,
  SPICE,
  OTHER,
};

enum unit_of_measurement {
  TEASPOON,
  TABLESPOON,
  PIECES,
  GRAM,
  MILLILITERS,
};

typedef struct Ingredient {
  char name[50];
  enum category category;
  enum unit_of_measurement unit_of_measurement;
  double amount;
} Ingredient_t; // Change this to not have _t in it

extern struct Ingredient liste[];

#endif
