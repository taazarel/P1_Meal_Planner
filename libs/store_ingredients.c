#include <stdio.h>
#include <string.h>
#include "store_ingredients.h"

#define MAX_INGREDIENT_LENGTH 50

static const char *unit_names[] = {"TEASPOON", "TABLESPOON", "PIECES", "GRAM", "MILLILITERS"};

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


int store_ingredients(const char *filename) {
    
    char input[MAX_INGREDIENT_LENGTH];
    double amount;
    int count = 0;

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Could not open file \n");
        return 0;
    }

    printf("What ingredients do you have? (To exit type 'q')\n");


    while (scanf(" %49[^\n]", input) == 1 && strcmp(input, "q") != 0) {

        int index = find_ingredients(input);
        
        if (index == -1) {
            printf("Not a ingredient %s\n", input);
            continue;
        }

        printf("Enter amount of %s in %s:", liste[index].name, unit_to_string(liste[index].unit_of_measurement));

        if (scanf("%lf", &amount) != 1 || amount <= 0) {
            printf("The entered number is not valid\n");
            continue;
        }
        
        fprintf(file, "%g %s %s\n", amount, unit_to_string(liste[index].unit_of_measurement), liste[index].name);
        count++;
    }

    fclose(file);
    return count;
}