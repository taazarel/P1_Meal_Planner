#include "include/menu.h"
#include <ncurses.h>
#include <stdio.h>
#include <string.h>
<<<<<<< HEAD
#include "menu.h"
#include "store_ingredients.h"

=======
>>>>>>> 86df202ed48250dab1f6b6f74f8fdbe3b9c51f2f

#ifndef RECIPE_FILE
#define RECIPE_FILE "../recipies/cream_potatoes.txt"
#endif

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

<<<<<<< HEAD
int next_page(void)
{
    int cursor = 0;
    for (;;)
    {
        
        clear();

        /* Kun keybinds */
        mvprintw(1, 2, "UP/DOWN: move");
        mvprintw(2, 2, "ENTER/SPACE: toggle   d: done   q: quit. r: show recipe");
        for (int i = 0; i < total; i ++)
        {
            char marker = ' ';
            if(i == cursor)
            {
                marker = '>';
            }
            mvprintw(3 + i, 2, "%c [] %s", marker, liste[i].name);
        }
        refresh();

        int key = getch();
        if(key == KEY_UP && cursor > 0)
        {
            cursor --;
        }
        if (key == KEY_DOWN && cursor < total - 1)
            {
                cursor++;
            }
        if (key == 'd' || key == 'D')
            return 0;
        if (key == 'q' || key == 'Q')
            return -1;
        if(key == 'r' || key == 'R')
        show_recipe();
    }
=======
int next_page(void) {
  for (;;) {
    clear();

    /* Kun keybinds */
    mvprintw(1, 2, "UP/DOWN: move");
    mvprintw(2, 2, "ENTER/SPACE: toggle   d: done   q: quit. r: show recipe");
    refresh();

    int key = getch();
    if (key == 'd' || key == 'D')
      return 0;
    if (key == 'q' || key == 'Q')
      return -1;
    if (key == 'r' || key == 'R')
      show_recipe();
  }
>>>>>>> 86df202ed48250dab1f6b6f74f8fdbe3b9c51f2f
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
        row += 2;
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
