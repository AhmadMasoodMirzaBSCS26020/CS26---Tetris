// Name: Ahmad Masood Mirza    Roll No: bscs26020
#include <iostream>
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
int score = 0;
int level = 1;
int points[5] = { 0, 100, 300, 500, 800 };
int seed = 12345;

int shapes[7][4][4] = {
    {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,1,1,0}, {0,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,1,0,0}, {1,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,1,1,0}, {1,1,0,0}, {0,0,0,0}},
    {{0,0,0,0}, {1,1,0,0}, {0,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {1,0,0,0}, {1,1,1,0}, {0,0,0,0}},
    {{0,0,0,0}, {0,0,1,0}, {1,1,1,0}, {0,0,0,0}}
};

unsigned char colors[11][3] = {
    {15, 15, 20},
    {0, 240, 240},
    {240, 240, 0},
    {160, 0, 240},
    {0, 240, 0},
    {240, 0, 0},
    {0, 0, 240},
    {240, 160, 0},
    {35, 35, 45},
    {255, 255, 255},
    {170, 170, 190}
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

char font_chars[] = "0123456789ACDEGILMNOPRSTUVX";
char font[27][16] = {
    "111101101101111",
    "010110010010111",
    "111001111100111",
    "111001111001111",
    "101101111001001",
    "111100111001111",
    "111100111101111",
    "111001001010010",
    "111101111101111",
    "111101111001111",
    "010101111101101",
    "111100100100111",
    "110101101101110",
    "111100111100111",
    "111100101101111",
    "111010010010111",
    "100100100100111",
    "101111111101101",
    "110101101101101",
    "111101101101111",
    "111101111100100",
    "110101110101101",
    "111100111001111",
    "111010010010010",
    "101101101101111",
    "101101101101010",
    "101101010101101"
};

void draw_text(int x, int y, const char text[], int scale, int ci) {
    for (int i = 0; text[i] != '\0'; i++) {
        int k = -1;
        for (int j = 0; j < 27; j++) {
            if (font_chars[j] == text[i]) k = j;
        }
        if (k >= 0) {
            for (int r = 0; r < 5; r++) {
                for (int c = 0; c < 3; c++) {
                    if (font[k][r * 3 + c] == '1') {
                        int px = x + i * 4 * scale + c * scale;
                        int py = y + r * scale;
                        fill_rect(px, py, px + scale - 1, py + scale - 1, ci);
                    }
                }
            }
        }
    }
}

void draw_number(int x, int y, int value, int scale, int ci) {
    char text[12];
    int n = 0;
    if (value == 0) {
        text[n++] = '0';
    }
    char digits[12];
    int d = 0;
    while (value > 0) {
        digits[d++] = '0' + value % 10;
        value = value / 10;
    }
    while (d > 0) {
        text[n++] = digits[--d];
    }
    text[n] = '\0';
    draw_text(x, y, text, scale, ci);
}

void draw_panel() {
    int px = COLS * CELL + 15;
    draw_text(px, 30, "SCORE", 3, 10);
    draw_number(px, 60, score, 3, 9);
    draw_text(px, 130, "LEVEL", 3, 10);
    draw_number(px, 160, level, 3, 9);
    draw_text(px, 230, "LINES", 3, 10);
    draw_number(px, 260, lines_cleared, 3, 9);
}

int random_piece() {
    int t = get_time() * 1000;
    seed = (seed * 75 + 74 + t) % 65537;
    return seed % 7;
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
    cur.type = random_piece();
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
        score = 0;
        level = 1;
    }
}

void clear_lines() {
    int count = 0;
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
            count++;
        } else {
            r--;
        }
    }
    score += points[count] * level;
    lines_cleared += count;
    level = lines_cleared / 10 + 1;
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
    img.W = COLS * CELL + 150;
    img.H = ROWS * CELL;

    double last_fall = 0;
    bool started = false;
    double move_time = 0;
    double drop_time = 0;

    cout << "===== TETRIS CONTROLS =====\n";
    cout << "Left/Right arrows: move | Up arrow: rotate | Down arrow: soft drop | Q: quit\n";

    while (display(img, 60)) {
        if (!started) {
            new_piece();
            started = true;
        }
        double now = get_time();
        double fall_delay = 0.6 - (level - 1) * 0.05;
        if (fall_delay < 0.1) fall_delay = 0.1;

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
        draw_panel();
    }
    return 0;
}
