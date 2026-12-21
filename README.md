# MealPlanner
Mealplanner gives a random dish from it's database of dishes based on the ingredients available in "fridge.txt".
It automatically removes any used ingredients from "fridge.txt" after giving a recipe.
Ingredients can be added interactively through the MealPlanner interface.

## Folder Structure
The bin folder is used for any endpoints which results in binary files, such as tests and the finished program.

./dishes is a database of available dishes.

./recipes is a database of those same dishes to be printed as instructions.

./libs and ./libs/include contain the library files necessary for compilation.

## Prerequisites
This program requires a curses library which comes included on UNIX-like systems but not on Windows.
If you are using windows, consider either using Windows Subsystem for Linux (WSL) if you have it installed, or installing a curses library such as pdcurses.

This program also requires Cmake.

## Building & Running the Program
At the root of the folder run
```bash
cmake -S . -B build && cmake --build build
```
Then run the program from the root folder with:
```bash
./build/bin/mealplanner
```
