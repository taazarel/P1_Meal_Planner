#include "include/menu.h"
#include "include/find_dish.h"
#include "include/ingredients_struct.h"
#include "include/load_ingredients.h"
#include "include/store_ingredients.h"
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_centered(int row, const char *text) {
  mvprintw(row, (COLS - (int)strlen(text)) / 2, "%s", text);
}

int welcome_page(void) {
  int cursor = 0;
  while (1) {
    clear();

    attron(A_BOLD);
    print_centered(LINES / 2 - 5, "WELCOME TO DISH FINDER");
    attroff(A_BOLD);

    if (cursor == 0) {
      attron(A_REVERSE);
      print_centered(LINES / 2 - 1, "Store Ingredients into Fridge");
      attroff(A_REVERSE);

      print_centered(LINES / 2 + 1,
                     "Give me a random dish from what I have already");
    } else if (cursor == 1) {
      print_centered(LINES / 2 - 1, "Store Ingredients into Fridge");

      attron(A_REVERSE);
      print_centered(LINES / 2 + 1,
                     "Give me a random dish from what I have already");
      attroff(A_REVERSE);
    }

    print_centered(LINES / 2 + 5, "ENTER: select | UP/DOWN: move | q: quit");
    refresh();

    int key = getch();
    if ((key == '\n' || key == KEY_ENTER || key == ' ') && cursor == 0) {
      return 1;
    } else if ((key == '\n' || key == KEY_ENTER || key == ' ') && cursor == 1) {
      const char *matching_dish = find_dish();
      if (matching_dish == NULL) {
        clear();
        mvprintw(1, 2,
                 "Error: Empty fridge, please fill before asking for a dish");
        mvprintw(2, 2, "Press any key to exit");
        refresh();
        getch();
        continue;
      }
      char *directory = "./recipes/";
      size_t total_length = strlen(directory) + strlen(matching_dish) + 1;
      char *filepath = (char *)malloc(total_length);
      if (filepath == NULL) {
        free(filepath);
        continue;
      }
      strcpy(filepath, directory);
      strcat(filepath, matching_dish);
      show_recipe(filepath);
      free(filepath);
    }
    if (key == 'q' || key == 'Q') {
      return 0;
    }
    if (key == KEY_UP && cursor > 0) {
      cursor--;
    }
    if (key == KEY_DOWN && cursor < 1) {
      cursor++;
    }
  }
}

int next_page(void) {
  int cursor = 0;
  int *selected = calloc(total, sizeof(int));
  double *amounts = calloc(total, sizeof(double));
  Ingredient_t ingredients[total];
  load_ingredients("fridge.txt", ingredients, total);
  while (1) {
    clear();

    /* Kun keybinds */
    mvprintw(1, 2, "UP/DOWN: move");
    mvprintw(2, 2,
             "ENTER/SPACE: toggle | d: done | q: quit. r: show random recipe");
    for (int i = 0; i < total; i++) {
      char marker = ' ';
      if (i == cursor) {
        marker = '>';
      }
      if (selected[i] == 0) {
        mvprintw(3 + i, 2, "%c [ ] %-15s| %.2lf %s", marker, liste[i].name,
                 ingredients[i].amount,
                 unit_to_string(liste[i].unit_of_measurement));
      } else {
        mvprintw(3 + i, 2, "%c [x] %-15s| %.2lf %s", marker, liste[i].name,
                 ingredients[i].amount,
                 unit_to_string(liste[i].unit_of_measurement));
      }
    }
    refresh();

    int key = getch();
    if (key == KEY_UP && cursor > 0) {
      cursor--;
    }
    if (key == KEY_DOWN && cursor < total - 1) {
      cursor++;
    }
    if (key == '\n' || key == KEY_ENTER || key == ' ') {
      mvprintw(3 + cursor, 2, "%c [x] %-15s| ", '>', liste[cursor].name);
      selected[cursor] = 1;
      refresh();
      double amount = store_ingredient_read(cursor);
      ingredients[cursor].amount += amount;
    }
    if (key == 'd' || key == 'D')
      return 0;
    if (key == 'q' || key == 'Q')
      return -1;
    if (key == 'r' || key == 'R') {
      const char *matching_dish = find_dish();
      if (matching_dish == NULL) {
        clear();
        mvprintw(1, 2,
                 "Error: Empty fridge, please fill before asking for a dish");
        mvprintw(2, 2, "Press any key to exit");
        refresh();
        getch();
        continue;
      }
      char *directory = "./recipes/";
      size_t total_length = strlen(directory) + strlen(matching_dish) + 1;
      char *filepath = (char *)malloc(total_length);
      if (filepath == NULL) {
        free(filepath);
        continue;
      }
      strcpy(filepath, directory);
      strcat(filepath, matching_dish);
      show_recipe(filepath);
      free(filepath);
    }
  }
  free(selected);
  free(amounts);
}

int show_recipe(char *filepath) {
  for (;;) {
    FILE *file = fopen(filepath, "r");
    char line[256];
    int row = 1;

    clear();

    if (file == NULL) {
      mvprintw(row, 2, "Could not open %s", filepath);
    } else {
      while (fgets(line, sizeof(line), file) != NULL) {
        mvprintw(row, 2, "%s", line);
        row += 1;
      }
      fclose(file);
    }

    mvprintw(row + 1, 2, "Press any key to exit");
    refresh();
    getch();
    return 0;
  }
}

int run_menu() {
  int result;

  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  if (!exists("fridge.txt")) {
    create_fridge();
  }
  if (welcome_page()) {
    result = next_page();
  } else {
    result = -1;
  }

  endwin();
  return result;
}
