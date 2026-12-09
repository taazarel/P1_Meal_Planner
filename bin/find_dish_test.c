#include "../libs/include/find_dish.h"
#include "../libs/store_ingredients.c"
#include <stdlib.h>
#include <time.h>

int main(void) {
  srand(time(NULL));
  char input;
  printf("Do you want to store ingredients? [y/n]\n");
  scanf("%c", &input);
  int ingredients = 0;
  if (input == 'y') {
    ingredients = store_ingredients();
  }
  char *matching_dish = find_dish();
  printf("The matching dish is: %s\n", matching_dish);
  return 0;
}
