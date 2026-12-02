#include "include/Ingredients_struct.h"

struct Ingredient liste[] = {{"potato", VEGETABLE, GRAM},
                             {"onion", VEGETABLE, PIECES},
                             {"oatmilk", PLANT_BASED, MILLILITERS},
                             {"plantoil", PLANT_BASED, TABLESPOON},
                             {"cheese", DAIRY_PRODUCT, GRAM},
                             {"cream", DAIRY_PRODUCT, MILLILITERS},
                             {"chips", SNACKS, GRAM},
                             {"carrot", VEGETABLE, GRAM},
                             {"broth", PLANT_BASED, PIECES},
                             {"chicken", MEAT, GRAM},
                             {"garlic", VEGETABLE, PIECES},
                             {"eggs", EGG_PRODUCT, PIECES},
                             {"bacon", MEAT, GRAM},
                             {"spinach", VEGETABLE, GRAM},
                             {"spaghetti", PASTA, GRAM},
                             {"flour", BREAD, GRAM},
                             {"butter", DAIRY_PRODUCT, GRAM},
                             {"milk", DAIRY_PRODUCT, MILLILITERS},
                             {"pork", MEAT, GRAM},
                             {"tomato", VEGETABLE, PIECES},
                             {"rice", PASTA, GRAM},
                             {"bread", BREAD, GRAM},
                             {"grated nutmeg", NUT, TEASPOON},
                             {"beef", MEAT, GRAM},
                             {"canned_tomato", VEGETABLE, GRAM}};

const int total = sizeof(liste) / sizeof(liste[0]);