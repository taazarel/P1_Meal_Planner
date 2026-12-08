#include "include/menu.h"
#include "include/find_dish.h"
#include "include/store_ingredients.h"
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_centered(int row, const char *text) {
  mvprintw(row, (COLS - (int)strlen(text)) / 2, "%s", text);
}

int welcome_page(void) {
  for (;;) {
    clear();

    attron(A_BOLD);
    print_centered(LINES / 2 - 3, "WELCOME TO DISH FINDER");
    attroff(A_BOLD);

    attron(A_REVERSE);
    print_centered(LINES / 2, "> Choose the ingredients you already have <");
    attroff(A_REVERSE);

    print_centered(LINES / 2 + 3, "ENTER: select    q: quit");
    refresh();

    int key = getch();
    if (key == '\n' || key == KEY_ENTER || key == ' ')
      return 1;
    if (key == 'q' || key == 'Q')
      return 0;
  }
}

int next_page(void) {
  int cursor = 0;
  for (;;) {

    clear();

    /* Kun keybinds */
    mvprintw(1, 2, "UP/DOWN: move");
    mvprintw(2, 2,
             "ENTER/SPACE: toggle   d: done   q: quit. r: show random recipe");
    for (int i = 0; i < total; i++) {
      char marker = ' ';
      if (i == cursor) {
        marker = '>';
      }
      mvprintw(3 + i, 2, "%c [] %s", marker, liste[i].name);
    }
    refresh();

    int key = getch();
    if (key == KEY_UP && cursor > 0) {
      cursor--;
    }
    if (key == KEY_DOWN && cursor < total - 1) {
      cursor++;
    }
    if (key == 'd' || key == 'D')
      return 0;
    if (key == 'q' || key == 'Q')
      return -1;
    if (key == 'r' || key == 'R') {
      char *matching_dish = find_dish();
      char *directory = "./recipes/";
      size_t total_length = strlen(directory) + strlen(matching_dish) + 1;
      char *filepath = (char *)malloc(total_length);
      strcpy(filepath, directory);
      strcat(filepath, matching_dish);
      show_recipe(filepath);
      free(filepath);
    }
  }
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

  if (welcome_page()) {
    result = next_page();
  } else {
    result = -1;
  }

  endwin();
  return result;
}
