
// Roll number: BSCS26028
#include "picture.h"
#include "helper.h"
#include <cstdlib>

const int ROWS = 20;
const int COLS = 10;
const int SIZE = 22;

Picture img;
int board[ROWS][COLS] = {};

int originalShapes[7][4][4] = {
    {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
    {{0,0,0,0},{0,1,1,0},{0,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{1,1,1,0},{0,1,0,0},{0,0,0,0}},
    {{0,0,0,0},{0,1,1,0},{1,1,0,0},{0,0,0,0}},
    {{0,0,0,0},{1,1,0,0},{0,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{1,0,0,0},{1,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{0,0,1,0},{1,1,1,0},{0,0,0,0}}
};

int shapes[7][4][4];

int colors[7][3] = {
    {0,220,230}, {240,220,0}, {170,70,220},
    {0,200,80}, {230,50,50}, {50,90,230}, {240,140,20}
};

int currentShape = 0;
int pieceX = 3;
int pieceY = 0;
int score = 0;
bool gameOver = false;

int digits[10][5][3] = {
    {{1,1,1},{1,0,1},{1,0,1},{1,0,1},{1,1,1}},
    {{0,1,0},{1,1,0},{0,1,0},{0,1,0},{1,1,1}},
    {{1,1,1},{0,0,1},{1,1,1},{1,0,0},{1,1,1}},
    {{1,1,1},{0,0,1},{1,1,1},{0,0,1},{1,1,1}},
    {{1,0,1},{1,0,1},{1,1,1},{0,0,1},{0,0,1}},
    {{1,1,1},{1,0,0},{1,1,1},{0,0,1},{1,1,1}},
    {{1,1,1},{1,0,0},{1,1,1},{1,0,1},{1,1,1}},
    {{1,1,1},{0,0,1},{0,1,0},{0,1,0},{0,1,0}},
    {{1,1,1},{1,0,1},{1,1,1},{1,0,1},{1,1,1}},
    {{1,1,1},{1,0,1},{1,1,1},{0,0,1},{1,1,1}}
};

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

void lockPiece() {
    int row = 0;

    while (row < 4) {
        int col = 0;

        while (col < 4) {
            if (shapes[currentShape][row][col] == 1) {
                int x = pieceX + col;
                int y = pieceY + row;

                if (x >= 0 && x < COLS && y >= 0 && y < ROWS) {
                    board[y][x] = currentShape + 1;
                }
            }
            col++;
        }
        row++;
    }
}

void clearRows() {
    int row = ROWS - 1;

    while (row >= 0) {
        int col = 0;
        bool full = true;

        while (col < COLS) {
            if (board[row][col] == 0) {
                full = false;
            }
            col++;
        }

        if (full) {
            int moveRow = row;

            while (moveRow > 0) {
                col = 0;

                while (col < COLS) {
                    board[moveRow][col] = board[moveRow - 1][col];
                    col++;
                }
                moveRow--;
            }

            col = 0;

            while (col < COLS) {
                board[0][col] = 0;
                col++;
            }

            score = score + 100;
        }
        else {
            row--;
        }
    }
}

void newPiece() {
    currentShape = rand() % 7;
    pieceX = 3;
    pieceY = 0;

    int row = 0;

    while (row < 4) {
        int col = 0;

        while (col < 4) {
            shapes[currentShape][row][col] = originalShapes[currentShape][row][col];
            col++;
        }
        row++;
    }

    if (!canMove(pieceX, pieceY, shapes[currentShape])) {
        gameOver = true;
    }
}

void restartGame() {
    int row = 0;

    while (row < ROWS) {
        int col = 0;

        while (col < COLS) {
            board[row][col] = 0;
            col++;
        }
        row++;
    }

    score = 0;
    gameOver = false;
    newPiece();
}

void drawBlock(int x, int y, int r, int g, int b) {
    int screenX = 50 + x * SIZE;
    int screenY = 20 + y * SIZE;

    drawRectangle(screenX, screenY, SIZE, SIZE, 40, 40, 40);
    drawRectangle(screenX + 2, screenY + 2, SIZE - 4, SIZE - 4, r, g, b);
}

void drawDigit(int number, int x, int y) {
    int row = 0;

    while (row < 5) {
        int col = 0;

        while (col < 3) {
            if (digits[number][row][col] == 1) {
                drawRectangle(x + col * 4, y + row * 4, 3, 3, 255, 255, 255);
            }
            col++;
        }
        row++;
    }
}

void drawScore() {
    drawRectangle(270, 20, 50, 35, 18, 20, 28);

    int number = score;
    int count = 0;
    int temp = number;

    if (temp == 0) {
        count = 1;
    }

    while (temp > 0) {
        count++;
        temp = temp / 10;
    }

    int values[10] = {};
    int i = count - 1;

    while (i >= 0) {
        values[i] = number % 10;
        number = number / 10;
        i--;
    }

    i = 0;

    while (i < count) {
        drawDigit(values[i], 270 + i * 14, 25);
        i++;
    }
}

void drawGame() {
    drawRectangle(0, 0, img.W, img.H, 18, 20, 28);

    int row = 0;

    while (row < ROWS) {
        int col = 0;

        while (col < COLS) {
            if (board[row][col] != 0) {
                int color = board[row][col] - 1;

                drawBlock(col, row,
                          colors[color][0],
                          colors[color][1],
                          colors[color][2]);
            }
            else {
                drawBlock(col, row, 65, 65, 65);
            }
            col++;
        }
        row++;
    }

    if (!gameOver) {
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

    drawScore();

    if (gameOver) {
        drawRectangle(55, 200, 210, 65, 150, 20, 20);
        drawRectangle(65, 210, 190, 45, 30, 20, 20);
    }
}

int main() {
    img.W = 320;
    img.H = 480;

    int row = 0;

    while (row < 7) {
        int col = 0;

        while (col < 4) {
            int i = 0;

            while (i < 4) {
                shapes[row][col][i] = originalShapes[row][col][i];
                i++;
            }
            col++;
        }
        row++;
    }

    currentShape = rand() % 7;

    double lastFallTime = 0;
    bool firstFrame = true;

    while (display(img, 60)) {

        if (firstFrame) {
            lastFallTime = get_time();
            firstFrame = false;
        }

        if (is_key_pressed(256)) {
            close_display();
        }

        if (gameOver) {
            if (is_key_pressed('R')) {
                restartGame();
                lastFallTime = get_time();
            }
        }
        else {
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

            double fallSpeed = 0.5;

            if (is_key_down(264)) {
                fallSpeed = 0.05;
            }

            if (get_time() - lastFallTime >= fallSpeed) {
                if (canMove(pieceX, pieceY + 1, shapes[currentShape])) {
                    pieceY++;
                }
                else {
                    lockPiece();
                    clearRows();
                    newPiece();
                }

                lastFallTime = get_time();
            }
        }

        drawGame();
    }

    return 0;
}
