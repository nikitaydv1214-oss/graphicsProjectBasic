#include <graphics.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <conio.h>

using namespace std;

int boardX = 100, boardY = 100;
int cell = 50;

void drawBoard() {
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, 0, 1);

    int num = 100;
    bool leftToRight = true;

    for (int i = 0; i < 10; i++) {
        int y = boardY + i * cell;

        for (int j = 0; j < 10; j++) {
            int x = leftToRight ? boardX + j * cell : boardX + (9 - j) * cell;

            rectangle(x, y, x + cell, y + cell);

            char buf[10];
            sprintf(buf, "%d", num--);
            outtextxy(x + 15, y + 15, buf);
        }
        leftToRight = !leftToRight;
    }
}

void getCoordinates(int pos, int &x, int &y) {
    int row = (100 - pos) / 10;
    int col = (pos - 1) % 10;
    bool leftToRight = (row % 2 == 0);

    int realCol = leftToRight ? col : 9 - col;

    x = boardX + realCol * cell + cell / 2;
    y = boardY + row * cell + cell / 2;
}

void drawSnakesLadders() {
    setlinestyle(SOLID_LINE, 0, 3);

    setcolor(RED);
    line(150, 450, 350, 150);
    line(250, 520, 450, 250);

    setcolor(GREEN);
    line(200, 500, 300, 300);
    line(150, 350, 220, 200);
}

void drawPlayer(int pos) {
    int x, y;
    getCoordinates(pos, x, y);

    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(x, y, 12, 12);
}

int rollDice() {
    return rand() % 6 + 1;
}

int checkSpecial(int pos) {
    if (pos == 4) return 14;
    if (pos == 9) return 31;
    if (pos == 21) return 42;

    if (pos == 17) return 7;
    if (pos == 54) return 34;
    if (pos == 62) return 19;

    return pos;
}

int main() {
    // FIXED: Use initwindow instead of initgraph
    initwindow(800, 700, "Snake & Ladder - Nikita Yadav");

    srand(time(0));
    int pos = 1;

    while (true) {
        cleardevice();

        setcolor(CYAN);
        settextstyle(DEFAULT_FONT, 0, 3);
        outtextxy(130, 40, "SNAKES AND LADDER GAME");

        settextstyle(DEFAULT_FONT, 0, 2);
        outtextxy(160, 70, "Created by: Nikita Yadav");

        drawBoard();
        drawSnakesLadders();
        drawPlayer(pos);

        setcolor(WHITE);
        outtextxy(10, 10, "Press ENTER to roll dice | Press ESC to exit");

        if (kbhit()) {
            int key = getch();

            if (key == 27) break; // ESC exit

            if (key == 13) { // ENTER pressed
                int dice = rollDice();

                char msg[40];
                sprintf(msg, "Dice Rolled: %d", dice);
                outtextxy(10, 30, msg);

                delay(800);

                if (pos + dice <= 100)
                    pos += dice;

                pos = checkSpecial(pos);

                if (pos == 100) {
                    cleardevice();
                    setcolor(GREEN);
                    settextstyle(DEFAULT_FONT, 0, 4);
                    outtextxy(150, 200, "YOU WIN, NIKITA YADAV!");
                    delay(4000);
                    break;
                }
            }
        }

        delay(50);
    }

    closegraph();
    return 0;
}


