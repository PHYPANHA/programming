#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_BULLETS 30
#define MAX_ENEMIES 15

/* ---------------------------------------------------------
 * ១. ការកំណត់រចនាសម្ព័ន្ធទិន្នន័យ (Structs) សម្រាប់វត្ថុក្នុងហ្គេម
 * --------------------------------------------------------- */
typedef struct {
    int x;
    int y;
    int hp;
    int score;
} Player;

typedef struct {
    int x;
    int y;
    int active; // 1 = កំពុងហោះលើអេក្រង់, 0 = ទំនេរ (អាចប្រើឡើងវិញបាន)
} Bullet;

typedef struct {
    int x;
    int y;
    int active; // 1 = កំពុងមានវត្តមាន, 0 = ត្រូវបានបាញ់ទម្លាក់ ឬមិនទាន់ចេញ
} Enemy;

/* ---------------------------------------------------------
 * ២. អនុគមន៍ជំនួយសម្រាប់គ្រប់គ្រងអេក្រង់ Console (កុំឱ្យញាក់)
 * --------------------------------------------------------- */
void hideCursor(void) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void resetCursor(void) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {0, 0};
    SetConsoleCursorPosition(hConsole, pos);
}

/* ---------------------------------------------------------
 * ៣. អនុគមន៍ចាប់ផ្តើមតម្លៃដំបូង (ប្រើ Pointer ដើម្បីកែទិន្នន័យដើម)
 * --------------------------------------------------------- */
void initGame(Player *p, Bullet *bullets, Enemy *enemies) {
    p->x = WIDTH / 2;
    p->y = HEIGHT - 1;
    p->hp = 3;
    p->score = 0;

    for (int i = 0; i < MAX_BULLETS; i++) {
        (bullets + i)->active = 0;
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        (enemies + i)->active = 0;
    }
}

/* ---------------------------------------------------------
 * ៤. ការបង្កើតគ្រាប់កាំភ្លើង និងសត្រូវថ្មី (Object Pool Pattern)
 * --------------------------------------------------------- */
void spawnBullet(Bullet *bullets, int startX, int startY) {
    for (int i = 0; i < MAX_BULLETS; i++) {
        Bullet *b = bullets + i; // ចង្អុលទៅគ្រាប់កាំភ្លើងនីមួយៗក្នុង Array
        if (!b->active) {
            b->x = startX;
            b->y = startY;
            b->active = 1;
            break;
        }
    }
}

void spawnEnemy(Enemy *enemies) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy *e = enemies + i; // ចង្អុលទៅសត្រូវនីមួយៗក្នុង Array
        if (!e->active) {
            e->x = rand() % WIDTH;
            e->y = 0;
            e->active = 1;
            break;
        }
    }
}

/* ---------------------------------------------------------
 * ៥. ការទទួលបញ្ជាពីអ្នកលេង (Process Input)
 * --------------------------------------------------------- */
void handleInput(Player *p, Bullet *bullets, int *isRunning) {
    while (_kbhit()) {
        int key = _getch();

        // គាំទ្រគ្រាប់ចុចព្រួញ (Arrow Keys)
        if (key == 0 || key == 224) {
            key = _getch();
            if (key == 75 && p->x > 0) {            // ព្រួញឆ្វេង
                p->x--;
            } else if (key == 77 && p->x < WIDTH - 1) { // ព្រួញស្តាំ
                p->x++;
            }
        } else {
            if ((key == 'a' || key == 'A') && p->x > 0) {
                p->x--;
            } else if ((key == 'd' || key == 'D') && p->x < WIDTH - 1) {
                p->x++;
            } else if (key == ' ') {
                spawnBullet(bullets, p->x, p->y - 1);
            } else if (key == 'q' || key == 'Q') {
                *isRunning = 0; // កែប្រែតម្លៃដើមតាមរយៈ Pointer
            }
        }
    }
}

/* ---------------------------------------------------------
 * ៦. ការធ្វើបច្ចុប្បន្នភាពទីតាំង និងពិនិត្យការប៉ះទង្គិច (Update State)
 * --------------------------------------------------------- */
void updateBullets(Bullet *bullets) {
    for (int i = 0; i < MAX_BULLETS; i++) {
        Bullet *b = bullets + i;
        if (b->active) {
            b->y--; // គ្រាប់ហោះឡើងលើ
            if (b->y < 0) {
                b->active = 0; // បិទសកម្មភាពពេលហោះផុតអេក្រង់
            }
        }
    }
}

void updateEnemies(Enemy *enemies, Player *p) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy *e = enemies + i;
        if (e->active) {
            e->y++; // សត្រូវហោះចុះក្រោម

            // ពិនិត្យបើសត្រូវបុកយន្តហោះអ្នកលេង ឬឆ្លងផុតបាតក្រោម
            if (e->y >= HEIGHT || (e->x == p->x && e->y == p->y)) {
                e->active = 0;
                p->hp--;
            }
        }
    }
}

void checkCollisions(Bullet *bullets, Enemy *enemies, Player *p) {
    for (int i = 0; i < MAX_BULLETS; i++) {
        Bullet *b = bullets + i;
        if (!b->active) continue;

        for (int j = 0; j < MAX_ENEMIES; j++) {
            Enemy *e = enemies + j;
            if (!e->active) continue;

            // បើគ្រាប់កាំភ្លើង និងសត្រូវនៅត្រង់កូអរដោណេ (x, y) ដូចគ្នា
            if (b->x == e->x && b->y == e->y) {
                b->active = 0;
                e->active = 0;
                p->score += 10;
                break; // គ្រាប់ ១ គ្រាប់បាញ់បានសត្រូវ ១ គ្រឿង
            }
        }
    }
}

/* ---------------------------------------------------------
 * ៧. ការគូរបង្ហាញលើអេក្រង់ (Render ដោយប្រើ Frame Buffer)
 * --------------------------------------------------------- */
void render(const Player *p, const Bullet *bullets, const Enemy *enemies) {
    char grid[HEIGHT][WIDTH];

    // លុបផ្ទៃតារាងឱ្យទទេជាមុន
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = ' ';
        }
    }

    // ដាក់ទីតាំងសត្រូវ ('V')
    for (int i = 0; i < MAX_ENEMIES; i++) {
        const Enemy *e = enemies + i;
        if (e->active && e->y >= 0 && e->y < HEIGHT && e->x >= 0 && e->x < WIDTH) {
            grid[e->y][e->x] = 'V';
        }
    }

    // ដាក់ទីតាំងគ្រាប់កាំភ្លើង ('|')
    for (int i = 0; i < MAX_BULLETS; i++) {
        const Bullet *b = bullets + i;
        if (b->active && b->y >= 0 && b->y < HEIGHT && b->x >= 0 && b->x < WIDTH) {
            grid[b->y][b->x] = '|';
        }
    }

    // ដាក់ទីតាំងយន្តហោះអ្នកលេង ('A')
    grid[p->y][p->x] = 'A';

    // ផ្គុំរូបភាពទាំងមូលចូលក្នុង String តែមួយ ដើម្បីបង្ហាញលឿន និងមិនញាក់អេក្រង់
    char frame[2048];
    int idx = 0;

    // គែមខាងលើ
    frame[idx++] = '+';
    for (int x = 0; x < WIDTH; x++) frame[idx++] = '-';
    frame[idx++] = '+';
    frame[idx++] = '\n';

    // តួអេក្រង់ហ្គេម
    for (int y = 0; y < HEIGHT; y++) {
        frame[idx++] = '|';
        for (int x = 0; x < WIDTH; x++) {
            frame[idx++] = grid[y][x];
        }
        frame[idx++] = '|';
        frame[idx++] = '\n';
    }

    // គែមខាងក្រោម
    frame[idx++] = '+';
    for (int x = 0; x < WIDTH; x++) frame[idx++] = '-';
    frame[idx++] = '+';
    frame[idx++] = '\n';

    // បង្ហាញពិន្ទុ និងឈាម (HUD)
    snprintf(frame + idx, sizeof(frame) - idx,
             " Score: %-6d | HP: %d      \n"
             " [A/D or Arrows]: Move | [Space]: Shoot | [Q]: Quit\n",
             p->score, p->hp);

    resetCursor();
    fputs(frame, stdout);
}

/* ---------------------------------------------------------
 * ៨. អនុគមន៍មេ (Main Game Loop)
 * --------------------------------------------------------- */
int main(void) {
    srand((unsigned int)time(NULL));
    system("cls");
    hideCursor();

    Player player;
    Bullet bullets[MAX_BULLETS];
    Enemy enemies[MAX_ENEMIES];

    initGame(&player, bullets, enemies);

    int isRunning = 1;
    int frameCount = 0;

    while (isRunning && player.hp > 0) {
        // ១. ទទួលបញ្ជា
        handleInput(&player, bullets, &isRunning);

        // ២. ផ្លាស់ទីគ្រាប់ និងពិនិត្យការប៉ះទង្គិច
        updateBullets(bullets);
        checkCollisions(bullets, enemies, &player);

        // ៣. ផ្លាស់ទីសត្រូវរៀងរាល់ ៦ ជុំ (ដើម្បីឱ្យសត្រូវហោះយឺតជាងគ្រាប់)
        if (frameCount % 6 == 0) {
            updateEnemies(enemies, &player);
            checkCollisions(bullets, enemies, &player);
        }

        // ៤. បង្កើតសត្រូវថ្មីរៀងរាល់ ១៦ ជុំ
        if (frameCount % 16 == 0) {
            spawnEnemy(enemies);
        }

        // ៥. គូរបង្ហាញលើអេក្រង់
        render(&player, bullets, enemies);

        Sleep(50); // កំណត់ល្បឿនប្រមាណ 20 FPS
        frameCount++;
    }

    render(&player, bullets, enemies);
    printf("\n==========================================\n");
    printf("   GAME OVER! Final Score: %d\n", player.score);
    printf("==========================================\n");
    printf("Press any key to exit...");
    _getch();

    return 0;
}