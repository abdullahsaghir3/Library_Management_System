// Text boxes and buttons
#include "screen.h"
using namespace std;

string title, author, student, searchText;
string message = "Welcome!";
int activeBox = 0, selected = -1, scrollRow = 0;

Font smallFont, bigFont;

// Loads a clear system font (raylib uses its default font if not found)
void loadFonts() {
    const char* path = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
    if (!FileExists(path)) path = "C:/Windows/Fonts/arial.ttf";
    smallFont = LoadFontEx(path, 18, 0, 0);
    bigFont = LoadFontEx(path, 30, 0, 0);
}

void drawLabel(const char* text, int x, int y, Color color, bool big) {
    Font f = big ? bigFont : smallFont;
    DrawTextEx(f, text, {(float)x, (float)y}, f.baseSize, 0, color);
}

int textWidth(const char* text) {
    return MeasureTextEx(smallFont, text, smallFont.baseSize, 0).x;
}

bool clicked(Rectangle r) {
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), r);
}

void textBox(int number, const char* label, string& text, float x, float y, float w) {
    Rectangle r = {x, y, w, 34};
    if (clicked(r)) activeBox = number;

    if (activeBox == number) {
        for (int key = GetCharPressed(); key > 0; key = GetCharPressed())
            if (key >= 32 && key <= 126 && key != '|' && text.size() < 24) text += (char)key;
        if (IsKeyPressed(KEY_BACKSPACE) && !text.empty()) text.pop_back();
    }

    drawLabel(label, x, y - 21, DARKGRAY);
    DrawRectangleRec(r, WHITE);
    DrawRectangleLinesEx(r, 2, activeBox == number ? DARKBLUE : LIGHTGRAY);
    drawLabel(text.c_str(), x + 8, y + 8, BLACK);

    // Blinking cursor shows where you are typing
    if (activeBox == number && (int)(GetTime() * 2) % 2 == 0)
        DrawRectangle(x + 9 + textWidth(text.c_str()), y + 7, 2, 20, BLACK);
}

bool button(const char* label, float x, float y, Color color) {
    Rectangle r = {x, y, 125, 36};
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    DrawRectangleRounded(r, 0.3f, 6, hover ? Fade(color, 0.8f) : color);
    drawLabel(label, x + (125 - textWidth(label)) / 2, y + 9, WHITE);
    return clicked(r);
}

void clearBoxes() {
    title = author = student = "";
    selected = -1;
}

void buttons() {
    if (button("Add", 30, 280, DARKBLUE)) {
        if (title.empty() || author.empty()) message = "Enter title and author.";
        else if (bookCount == MAX_BOOKS) message = "Library is full.";
        else { addBook(title, author); clearBoxes(); message = "Book added."; }
    }
    if (button("Clear", 165, 280, GRAY)) clearBoxes();
    if (button("Backup", 30, 420, DARKGRAY)) { saveBooks("books_backup.txt"); message = "Backup saved."; }

    // These buttons need a selected book
    bool update = button("Update", 30, 326, BLUE);
    bool remove = button("Delete", 165, 326, MAROON);
    bool issue  = button("Issue", 30, 372, DARKGREEN);
    bool giveBack = button("Return", 165, 372, DARKPURPLE);

    if (!(update || remove || issue || giveBack)) return;
    if (selected == -1) { message = "Select a book first."; return; }
    Book& b = books[selected];

    if (update) {
        if (title.empty() || author.empty()) message = "Enter title and author.";
        else { updateBook(selected, title, author); message = "Book updated."; }
    } else if (remove) {
        if (!b.borrower.empty()) message = "Return the book first.";
        else { deleteBook(selected); clearBoxes(); message = "Book deleted."; }
    } else if (issue) {
        if (!b.borrower.empty()) message = "Already issued.";
        else if (student.empty()) message = "Enter student name.";
        else { b.borrower = student; saveBooks(); message = "Book issued."; }
    } else {
        if (b.borrower.empty()) message = "Book was not issued.";
        else { b.borrower = student = ""; saveBooks(); message = "Book returned."; }
    }
}
