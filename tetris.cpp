// Name: Ahmad Masood Mirza    Roll No: bscs26020
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "picture.h"
#include "helper.h"
using namespace std;

const int COLS = 10;
const int ROWS = 20;
const int CELL = 30;

struct Piece {
    int type;
    int x;
    int y;
    int grid[4][4];
};

Picture img;
int board[ROWS][COLS];
Piece cur;
int lines_cleared = 0;

int shapes[7][4][4] = {
    {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,1,1,0}, {0,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,1,0,0}, {1,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,1,1,0}, {1,1,0,0}, {0,0,0,0}},
    {{0,0,0,0}, {1,1,0,0}, {0,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {1,0,0,0}, {1,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,0,1,0}, {1,1,1,0}, {0,0,0,0}}
};

unsigned char colors[9][3] = {
    {15, 15, 20},
    {0, 240, 240},
    {240, 240, 0},
    {160, 0, 240},
    {0, 240, 0},
    {240, 0, 0},
    {0, 0, 240},
    {240, 160, 0},
    {35, 35, 45}
};

void fill_rect(int x1, int y1, int x2, int y2, int ci) {
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
                img.pic[y][x][0] = colors[ci][0];
                img.pic[y][x][1] = colors[ci][1];
                img.pic[y][x][2] = colors[ci][2];
            }
        }
    }
}

void draw_cell(int col, int row, int ci) {
    if (row < 0) return;
    fill_rect(col * CELL + 1, row * CELL + 1, col * CELL + CELL - 2, row * CELL + CELL - 2, ci);
}

void draw_board() {
    fill_rect(0, 0, img.W - 1, img.H - 1, 0);
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] == 0) {
                draw_cell(c, r, 8);
            } else {
                draw_cell(c, r, board[r][c]);
            }
        }
    }
}

void draw_piece() {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (cur.grid[r][c] == 1) {
                draw_cell(cur.x + c, cur.y + r, cur.type + 1);
            }
        }
    }
}

bool collides(const Piece& p, int nx, int ny) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (p.grid[r][c] == 1) {
                int bx = nx + c;
                int by = ny + r;
                if (bx < 0 || bx >= COLS || by >= ROWS) return true;
                if (by >= 0 && board[by][bx] != 0) return true;
            }
        }
    }
    return false;
}

void new_piece() {
    cur.type = rand() % 7;
    cur.x = 3;
    cur.y = 0;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            cur.grid[r][c] = shapes[cur.type][r][c];
        }
    }
    if (collides(cur, cur.x, cur.y)) {
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                board[r][c] = 0;
            }
        }
        lines_cleared = 0;
    }
}

void clear_lines() {
    int r = ROWS - 1;
    while (r >= 0) {
        bool full = true;
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] == 0) full = false;
        }
        if (full) {
            for (int k = r; k > 0; k--) {
                for (int c = 0; c < COLS; c++) {
                    board[k][c] = board[k - 1][c];
                }
            }
            for (int c = 0; c < COLS; c++) {
                board[0][c] = 0;
            }
            lines_cleared++;
            cout << "Lines: " << lines_cleared << "\n";
        } else {
            r--;
        }
    }
}

void lock_piece() {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (cur.grid[r][c] == 1 && cur.y + r >= 0) {
                board[cur.y + r][cur.x + c] = cur.type + 1;
            }
        }
    }
    clear_lines();
    new_piece();
}

void rotate_piece() {
    Piece t = cur;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            t.grid[r][c] = cur.grid[3 - c][r];
        }
    }
    int kicks[5] = { 0, -1, 1, -2, 2 };
    for (int i = 0; i < 5; i++) {
        if (!collides(t, cur.x + kicks[i], cur.y)) {
            cur = t;
            cur.x += kicks[i];
            return;
        }
    }
}

int main() {
    img.W = COLS * CELL;
    img.H = ROWS * CELL;
    srand((unsigned)time(0));
    new_piece();

    double fall_delay = 0.6;
    double last_fall = 0;
    double move_time = 0;
    double drop_time = 0;

    cout << "===== TETRIS CONTROLS =====\n";
    cout << "Left/Right arrows: move | Up arrow: rotate | Down arrow: soft drop | Q: quit\n";

    while (display(img, 60)) {
        double now = get_time();

        if (is_key_pressed('Q')) {
            close_display();
        }

        if (is_key_pressed(263) || (is_key_down(263) && now - move_time > 0.12)) {
            move_time = now;
            if (!collides(cur, cur.x - 1, cur.y)) cur.x--;
        }
        if (is_key_pressed(262) || (is_key_down(262) && now - move_time > 0.12)) {
            move_time = now;
            if (!collides(cur, cur.x + 1, cur.y)) cur.x++;
        }
        if (is_key_pressed(265)) {
            rotate_piece();
        }
        if (is_key_down(264) && now - drop_time > 0.05) {
            drop_time = now;
            if (!collides(cur, cur.x, cur.y + 1)) cur.y++;
        }

        if (now - last_fall >= fall_delay) {
            last_fall = now;
            if (!collides(cur, cur.x, cur.y + 1)) {
                cur.y++;
            } else {
                lock_piece();
            }
        }

        draw_board();
        draw_piece();
    }
    return 0;
}
