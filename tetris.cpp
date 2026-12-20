
// Roll number: BSCS26028
#include "picture.h"
#include "helper.h"
#include <cstdlib>

const int ROWS = 20;
const int COLS = 10;
const int SIZE = 22;

Picture img;
int board[ROWS][COLS] = {};

int shapes[7][4][4] = {
    {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
    {{0,0,0,0},{0,1,1,0},{0,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{1,1,1,0},{0,1,0,0},{0,0,0,0}},
    {{0,0,0,0},{0,1,1,0},{1,1,0,0},{0,0,0,0}},
    {{0,0,0,0},{1,1,0,0},{0,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{1,0,0,0},{1,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{0,0,1,0},{1,1,1,0},{0,0,0,0}}
};

int colors[7][3] = {
    {0,220,230}, {240,220,0}, {170,70,220},
    {0,200,80}, {230,50,50}, {50,90,230}, {240,140,20}
};

int currentShape = 0;
int pieceX = 3;
int pieceY = 0;

void drawRectangle(int x, int y, int width, int height, int r, int g, int b) {
    int row = y;

    while (row < y + height) {
        int col = x;

        while (col < x + width) {
            if (row >= 0 && row < img.H && col >= 0 && col < img.W) {
                img.pic[row][col][0] = r;
                img.pic[row][col][1] = g;
                img.pic[row][col][2] = b;
            }
            col++;
        }
        row++;
    }
}

bool canMove(int newX, int newY, int testShape[4][4]) {
    int row = 0;

    while (row < 4) {
        int col = 0;

        while (col < 4) {
            if (testShape[row][col] == 1) {
                int x = newX + col;
                int y = newY + row;

                if (x < 0 || x >= COLS || y < 0 || y >= ROWS) {
                    return false;
                }

                if (board[y][x] != 0) {
                    return false;
                }
            }
            col++;
        }
        row++;
    }

    return true;
}

void rotatePiece() {
    int newShape[4][4] = {};

    int row = 0;

    while (row < 4) {
        int col = 0;

        while (col < 4) {
            newShape[col][3 - row] = shapes[currentShape][row][col];
            col++;
        }
        row++;
    }

    if (canMove(pieceX, pieceY, newShape)) {
        row = 0;

        while (row < 4) {
            int col = 0;

            while (col < 4) {
                shapes[currentShape][row][col] = newShape[row][col];
                col++;
            }
            row++;
        }
    }
}

void drawBlock(int x, int y, int r, int g, int b) {
    int screenX = 50 + x * SIZE;
    int screenY = 20 + y * SIZE;

    drawRectangle(screenX, screenY, SIZE, SIZE, 40, 40, 40);
    drawRectangle(screenX + 2, screenY + 2, SIZE - 4, SIZE - 4, r, g, b);
}

void drawGame() {
    drawRectangle(0, 0, img.W, img.H, 18, 20, 28);

    int row = 0;

    while (row < ROWS) {
        int col = 0;

        while (col < COLS) {
            drawBlock(col, row, 65, 65, 65);
            col++;
        }
        row++;
    }

    row = 0;

    while (row < 4) {
        int col = 0;

        while (col < 4) {
            if (shapes[currentShape][row][col] == 1) {
                drawBlock(pieceX + col, pieceY + row,
                          colors[currentShape][0],
                          colors[currentShape][1],
                          colors[currentShape][2]);
            }
            col++;
        }
        row++;
    }
}

int main() {
    img.W = 320;
    img.H = 480;

    currentShape = rand() % 7;

    double lastFallTime = 0;
    bool firstFrame = true;

    while (display(img, 60)) {

        if (firstFrame) {
            lastFallTime = get_time();
            firstFrame = false;
        }

        if (is_key_pressed(263) || is_key_pressed('A')) {
            if (canMove(pieceX - 1, pieceY, shapes[currentShape])) {
                pieceX--;
            }
        }

        if (is_key_pressed(262) || is_key_pressed('D')) {
            if (canMove(pieceX + 1, pieceY, shapes[currentShape])) {
                pieceX++;
            }
        }

        if (is_key_pressed(265)) {
            rotatePiece();
        }

        if (is_key_down(264)) {
            if (canMove(pieceX, pieceY + 1, shapes[currentShape])) {
                pieceY++;
            }
        }

        if (get_time() - lastFallTime >= 0.5) {
            if (canMove(pieceX, pieceY + 1, shapes[currentShape])) {
                pieceY++;
            }

            lastFallTime = get_time();
        }

        if (is_key_pressed(256)) {
            close_display();
        }

        drawGame();
    }

    return 0;
}
