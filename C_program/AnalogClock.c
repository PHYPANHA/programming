#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
    #include <windows.h>
    #define SLEEP_ONE_SECOND() Sleep(1000)
    #define CLEAR_SCREEN() system("cls")
#else
    #include <unistd.h>
    #define SLEEP_ONE_SECOND() sleep(1)
    #define CLEAR_SCREEN() printf("\033[H\033[J")
#endif

#define WIDTH 41
#define HEIGHT 21
#define RADIUS 9.0
#define PI 3.14159265358979323846

/* Plot a line segment onto the character grid using Bresenham's algorithm */
static void draw_line(char grid[HEIGHT][WIDTH], int x0, int y0, int x1, int y1, char ch) {
    int dx = abs(x1 - x0);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = -abs(y1 - y0);
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;

    while (1) {
        if (x0 >= 0 && x0 < WIDTH && y0 >= 0 && y0 < HEIGHT) {
            grid[y0][x0] = ch;
        }
        if (x0 == x1 && y0 == y1) {
            break;
        }
        int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
}

/* Convert polar angle (0 = 12 o'clock, clockwise) and length into grid coordinates */
static void hand_endpoint(int cx, int cy, double angle_rad, double length, double aspect_x, int *out_x, int *out_y) {
    *out_x = cx + (int)round(sin(angle_rad) * length * aspect_x);
    *out_y = cy - (int)round(cos(angle_rad) * length);
}

int main(void) {
    char grid[HEIGHT][WIDTH];
    char time_str[16];
    int cx = WIDTH / 2;
    int cy = HEIGHT / 2;
    double aspect_x = 2.0; /* Terminal characters are taller than they are wide */

    printf("Analog Clock (Press Ctrl+C to stop)\n");
    SLEEP_ONE_SECOND();

    while (1) {
        time_t now = time(NULL);
        struct tm *local = localtime(&now);

        if (local == NULL) {
            fprintf(stderr, "Error retrieving local time.\n");
            return 1;
        }

        /* Clear grid with spaces */
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                grid[y][x] = ' ';
            }
        }

        /* Draw circular clock dial and 12 hour markers */
        for (int deg = 0; deg < 360; deg += 2) {
            double rad = deg * (PI / 180.0);
            int px = cx + (int)round(sin(rad) * RADIUS * aspect_x);
            int py = cy - (int)round(cos(rad) * RADIUS);
            if (px >= 0 && px < WIDTH && py >= 0 && py < HEIGHT) {
                grid[py][px] = '.';
            }
        }

        for (int h = 0; h < 12; h++) {
            double rad = (h * 30.0) * (PI / 180.0);
            int hx = cx + (int)round(sin(rad) * RADIUS * aspect_x);
            int hy = cy - (int)round(cos(rad) * RADIUS);
            if (hx >= 0 && hx < WIDTH && hy >= 0 && hy < HEIGHT) {
                grid[hy][hx] = (h % 3 == 0) ? '+' : 'o';
            }
        }

        /* Compute smooth hand angles in radians (clockwise from 12 o'clock) */
        double sec = (double)local->tm_sec;
        double min = (double)local->tm_min + sec / 60.0;
        double hour = (double)(local->tm_hour % 12) + min / 60.0;

        double sec_angle = (sec / 60.0) * 2.0 * PI;
        double min_angle = (min / 60.0) * 2.0 * PI;
        double hour_angle = (hour / 12.0) * 2.0 * PI;

        int sx, sy, mx, my, hx, hy;
        hand_endpoint(cx, cy, hour_angle, RADIUS * 0.48, aspect_x, &hx, &hy);
        hand_endpoint(cx, cy, min_angle, RADIUS * 0.72, aspect_x, &mx, &my);
        hand_endpoint(cx, cy, sec_angle, RADIUS * 0.85, aspect_x, &sx, &sy);

        /* Draw hands in priority order: hour, minute, second, then center pivot */
        draw_line(grid, cx, cy, hx, hy, '#');
        draw_line(grid, cx, cy, mx, my, '*');
        draw_line(grid, cx, cy, sx, sy, '.');
        grid[cy][cx] = '@';

        /* Redraw screen cleanly */
        CLEAR_SCREEN();
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                putchar(grid[y][x]);
            }
            putchar('\n');
        }

        strftime(time_str, sizeof(time_str), "%H:%M:%S", local);
        printf("\n  Digital Readout: %s  (Ctrl+C to stop)\n", time_str);
        fflush(stdout);

        SLEEP_ONE_SECOND();
    }

    return 0;

    /* How to Run
    gcc -Wall -Wextra analog_clock.c -lm -o analog_clock.exe
    analog_clock.exe
    */
}