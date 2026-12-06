#include "../libs/include/find_dish.h"
#include "../libs/store_ingredients.c"
#include <stdlib.h>
#include <time.h>

int main(void) {
  srand(time(NULL));
  int ingredients_count = store_ingredients();
  char *matching_dish = find_dish();
  printf("%s", matching_dish);
  return 0;
}
