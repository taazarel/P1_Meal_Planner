#include "../libs/include/find_dish.h"
#include "../libs/store_ingredients.c"
#include <stdlib.h>
#include <time.h>

int main(void) {
  srand(time(NULL));
  // printf("Get's here!\n");
  char input;
  printf("Do you want to store ingredients? [y/n]\n");
  scanf("%c", &input);
  int ingredients = 0;
  if (input == 'y') {
    ingredients = store_ingredients();
  }
  // printf("Ingredient count: %d\n", ingredients);
  char *matching_dish = find_dish();
  printf("%s", matching_dish);
  return 0;
}
