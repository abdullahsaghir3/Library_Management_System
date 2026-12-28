// Book list and main program
#include "screen.h"
using namespace std;

void bookList() {
    DrawRectangle(320, 120, 650, 32, DARKBLUE);
    drawLabel("ID", 332, 127, WHITE);
    drawLabel("TITLE", 390, 127, WHITE);
    drawLabel("AUTHOR", 640, 127, WHITE);
    drawLabel("STATUS", 865, 127, WHITE);

    int found[MAX_BOOKS];
    int count = 0;
    for (int i = 0; i < bookCount; i++)
        if (books[i].title.find(searchText) != string::npos || books[i].author.find(searchText) != string::npos)
            found[count++] = i;

    scrollRow -= (int)GetMouseWheelMove();   // scroll with mouse wheel
    if (scrollRow > count - 12) scrollRow = count - 12;
    if (scrollRow < 0) scrollRow = 0;

    for (int row = 0; row < 12 && scrollRow + row < count; row++) {
        int i = found[scrollRow + row];
        Book b = books[i];
        float y = 154 + row * 34;
        Rectangle line = {320, y, 650, 32};

        if (clicked(line)) {
            selected = i;
            title = b.title;
            author = b.author;
            student = b.borrower;
            message = "Book selected.";
        }

        DrawRectangleRec(line, selected == i ? SKYBLUE : WHITE);
        drawLabel(TextFormat("%d", b.id), 332, y + 7, BLACK);
        drawLabel(b.title.c_str(), 390, y + 7, BLACK);
        drawLabel(b.author.c_str(), 640, y + 7, BLACK);
        drawLabel(b.borrower.empty() ? "Available" : "Issued", 865, y + 7,
                 b.borrower.empty() ? DARKGREEN : RED);
    }
}

int main() {
    InitWindow(1000, 600, "Library Management System");
    SetTargetFPS(60);
    loadFonts();
    loadBooks();

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        drawLabel("LIBRARY MANAGEMENT SYSTEM", 30, 18, DARKBLUE, true);

        textBox(1, "Book Title", title, 30, 100, 260);
        textBox(2, "Author", author, 30, 162, 260);
        textBox(3, "Student Name", student, 30, 224, 260);
        textBox(4, "Search (title or author)", searchText, 320, 76, 650);

        bookList();
        buttons();
        drawLabel(message.c_str(), 30, 480, DARKBLUE);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
