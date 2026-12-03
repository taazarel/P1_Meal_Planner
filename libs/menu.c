#include <stdio.h>
#include <ncurses.h> 
#include <string.h>
#include "menu.h"
#include "store_ingredients.h"


#ifndef RECIPE_FILE
#define RECIPE_FILE "../recipies/cream_potatoes.txt"
#endif

void print_centered(int row, const char *text)
{
    mvprintw(row, (COLS - (int)strlen(text)) / 2, "%s", text);
}

int welcome_page(void)
{
    for (;;)
    {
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
}

int show_recipe(void)
{
    for (;;)
    {
        FILE *file = fopen(RECIPE_FILE, "r");
    char line[256];
    int row = 1;

    clear();

    if (file == NULL) {
        mvprintw(row, 2, "Could not open %s", RECIPE_FILE);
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


int run_menu()
{
    int result;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);

    if (welcome_page())
    {
        result = next_page();   
    }
    else
    {
        result = -1;
    }

    endwin();
    return result;
}
