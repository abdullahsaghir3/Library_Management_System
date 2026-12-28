#ifndef SCREEN_H
#define SCREEN_H
#include "raylib.h"
#include "books.h"

extern std::string title, author, student, searchText, message;
extern int selected, scrollRow;

void loadFonts();
void drawLabel(const char* text, int x, int y, Color color, bool big = false);
bool clicked(Rectangle r);
void textBox(int number, const char* label, std::string& text, float x, float y, float w);
void buttons();

#endif
