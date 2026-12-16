#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define IMG_W 800
#define IMG_H 1200
#define PI 3.14159265358979323846

typedef struct {
    double r;
    double g;
    double b;
} RGBf;

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} RGB8;

static void setup_console_utf8_and_ansi(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode)) {
            SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }
#endif
}

static double clamp01(double v) {
    if (v < 0.0) return 0.0;
    if (v > 1.0) return 1.0;
    return v;
}

static double smoothstep(double e0, double e1, double x) {
    double t = clamp01((x - e0) / (e1 - e0));
    return t * t * (3.0 - 2.0 * t);
}

static double hash2(int x, int y) {
    unsigned int h = (unsigned int)(x * 374761393 + y * 668265263);
    h = (h ^ (h >> 13)) * 1274126177u;
    return (double)((h ^ (h >> 16)) & 0xFFFFFFu) / (double)0xFFFFFFu;
}

static double vnoise(double x, double y) {
    int ix = (int)floor(x);
    int iy = (int)floor(y);
    double fx = x - ix;
    double fy = y - iy;
    double ux = fx * fx * (3.0 - 2.0 * fx);
    double uy = fy * fy * (3.0 - 2.0 * fy);

    double a = hash2(ix, iy);
    double b = hash2(ix + 1, iy);
    double c = hash2(ix, iy + 1);
    double d = hash2(ix + 1, iy + 1);

    return (a * (1.0 - ux) + b * ux) * (1.0 - uy) +
           (c * (1.0 - ux) + d * ux) * uy;
}

static double fbm(double x, double y) {
    double sum = 0.0, amp = 0.5, freq = 1.0;
    for (int i = 0; i < 4; i++) {
        sum += amp * vnoise(x * freq, y * freq);
        freq *= 2.02;
        amp *= 0.5;
    }
    return sum;
}

static RGBf mix_rgbf(RGBf a, RGBf b, double t) {
    t = clamp01(t);
    RGBf out;
    out.r = a.r + (b.r - a.r) * t;
    out.g = a.g + (b.g - a.g) * t;
    out.b = a.b + (b.b - a.b) * t;
    return out;
}

static double sd_ellipse(double px, double py, double cx, double cy, double rx, double ry) {
    double dx = (px - cx) / rx;
    double dy = (py - cy) / ry;
    return (sqrt(dx * dx + dy * dy) - 1.0) * fmin(rx, ry);
}

static RGBf render_pixel(int px, int py) {
    double x = (double)px;
    double y = (double)py;
    double cx = IMG_W * 0.50;

    /* Soft studio backdrop */
    double bg_n = fbm(x * 0.008, y * 0.008);
    RGBf col = mix_rgbf((RGBf){234, 236, 240}, (RGBf){250, 250, 252},
                          clamp01(0.65 + (bg_n - 0.5) * 0.25));

    /* Subtle light coming from upper-left */
    double key_l = clamp01(0.55 - (x - cx) / 700.0 - (y - 360.0) / 1100.0);

    /* 1. Suit Jacket, Pinstripes, Shirt Collar & Navy Tie */
    if (y >= 710.0) {
        double t_y = (y - 710.0) / (IMG_H - 710.0);
        double half_w = 215.0 + t_y * 195.0;
        double sh_arch = 735.0 + pow(fabs(x - cx) / 400.0, 1.7) * 130.0;

        if (y >= sh_arch && fabs(x - cx) <= half_w) {
            double p_stripe = pow(0.5 + 0.5 * cos((x - cx) * 0.34), 6.0);
            double fold = 0.5 + 0.3 * sin((x - cx) * 0.018) + 0.2 * cos(y * 0.02);
            double s_tone = clamp01(fold * 0.65 + key_l * 0.30 + p_stripe * 0.14);
            col = mix_rgbf((RGBf){24, 30, 42}, (RGBf){66, 78, 98}, s_tone);

            /* Soft lapel crease */
            double lx_line = 24.0 + (y - sh_arch) * 0.25;
            double lapel_d = fabs(fabs(x - cx) - lx_line);
            if (lapel_d < 4.5 && y < 1120.0) {
                col = mix_rgbf(col, (RGBf){14, 18, 26}, (1.0 - lapel_d / 4.5) * 0.7);
            }

            /* Dress shirt V-neck */
            double shirt_half = 58.0 + (y - sh_arch) * 0.24;
            if (fabs(x - cx) < shirt_half && y < 1150.0) {
                double sh_shade = clamp01(0.75 + key_l * 0.22 - fabs(x - cx) / (shirt_half * 2.4));
                col = mix_rgbf((RGBf){195, 192, 184}, (RGBf){248, 246, 240}, sh_shade);

                /* Left & right shirt collars */
                double collar_edge = fabs(fabs(x - cx) - (16.0 + (y - sh_arch) * 0.45));
                if (y < sh_arch + 95.0 && collar_edge < 3.0) {
                    col = mix_rgbf(col, (RGBf){150, 146, 138}, 0.55);
                }

                /* Tie knot & blade */
                double knot_d = sd_ellipse(x, y, cx, sh_arch + 66.0, 22.0, 19.0);
                if (knot_d <= 0.0) {
                    double k_shade = clamp01(0.45 + key_l * 0.5 - knot_d * 0.01);
                    col = mix_rgbf((RGBf){12, 22, 66}, (RGBf){42, 68, 148}, k_shade);
                } else {
                    double blade_w = 13.0 + fmax(0.0, (y - (sh_arch + 80.0)) * 0.085);
                    if (y >= sh_arch + 78.0 && fabs(x - cx) <= blade_w) {
                        double b_sheen = 0.5 + 0.5 * cos(((x - cx) / blade_w) * PI * 0.5);
                        col = mix_rgbf((RGBf){10, 18, 56}, (RGBf){44, 72, 154},
                                         clamp01(b_sheen * 0.75 + key_l * 0.25));
                    }
                }
            }
        }
    }

    /* 2. Neck & Chin Shadow */
    if (y >= 585.0 && y <= 785.0 && fabs(x - cx) <= 88.0) {
        double nx = (x - cx) / 88.0;
        double chin_y = 625.0 + nx * nx * 38.0;
        if (y >= chin_y) {
            double cyl = sqrt(fmax(0.0, 1.0 - nx * nx * 0.85));
            double chin_ao = smoothstep(chin_y, chin_y + 52.0, y);
            double neck_tone = clamp01(cyl * 0.72 * chin_ao + key_l * 0.22);
            col = mix_rgbf((RGBf){124, 86, 62}, (RGBf){216, 170, 138}, neck_tone);
        }
    }

    /* 3. Ears */
    for (int side = -1; side <= 1; side += 2) {
        double ex = cx + side * 136.0;
        double ey = 445.0;
        double d_ear = sd_ellipse(x, y, ex, ey, 24.0, 48.0);
        if (d_ear <= 0.0) {
            double helix = fabs(sd_ellipse(x, y, ex - side * 3.0, ey, 14.0, 32.0));
            double e_tone = clamp01(0.42 + 0.35 * sin(helix * 0.28) + ((side == -1) ? 0.15 : 0.0));
            col = mix_rgbf((RGBf){136, 96, 70}, (RGBf){210, 164, 134}, e_tone);
        }
    }

    /* 4. Face Sculpting, Skin Texture, Eyes, Nose & Lips */
    double face_cy = 425.0;
    double rx = 136.0;
    double ry = 198.0;
    double taper = 1.0 - 0.24 * smoothstep(face_cy, face_cy + ry, y);
    double fx = (x - cx) / (rx * taper);
    double fy = (y - face_cy) / ry;
    double r2 = fx * fx + fy * fy;

    if (r2 <= 1.0) {
        double nz = sqrt(fmax(0.05, 1.0 - r2));
        double ndotl = fmax(0.0, (-fx * 0.72) * (-0.36) + (-fy * 0.72) * (-0.28) + nz * 0.89);

        /* Subtle cheek contours & skin micro-texture */
        double cheek_l = exp(-(pow((x - (cx - 58.0)) / 42.0, 2.0) + pow((y - 468.0) / 36.0, 2.0)));
        double cheek_r = exp(-(pow((x - (cx + 58.0)) / 42.0, 2.0) + pow((y - 468.0) / 36.0, 2.0)));
        double pore = (vnoise(x * 0.45, y * 0.45) - 0.5) * 0.045;
        double stubble = 0.0;
        if (y > 495.0 && y < 605.0 && fabs(x - cx) < 95.0) {
            stubble = 0.08 * vnoise(x * 0.85, y * 0.85) * smoothstep(495.0, 525.0, y);
        }

        double tone = clamp01(ndotl * 0.88 + (cheek_l + cheek_r) * 0.06 + pore - stubble);
        col = (tone < 0.55)
                  ? mix_rgbf((RGBf){134, 94, 68}, (RGBf){206, 162, 130}, tone / 0.55)
                  : mix_rgbf((RGBf){206, 162, 130}, (RGBf){236, 194, 162}, (tone - 0.55) / 0.45);

        /* Eyes & Eyebrows */
        for (int side = -1; side <= 1; side += 2) {
            double eye_x = cx + side * 52.0;
            double eye_y = 402.0;

            /* Eyebrow */
            double brow_y = eye_y - 24.0 - 3.5 * cos(((x - eye_x) / 38.0) * (PI * 0.5));
            double brow_dy = fabs(y - brow_y);
            if (fabs(x - eye_x) <= 38.0 && brow_dy <= 6.5) {
                double hair_g = vnoise(x * 0.7, y * 1.3);
                double mask = (1.0 - pow(fabs(x - eye_x) / 38.0, 1.6)) * (1.0 - brow_dy / 6.5);
                if (mask * (0.55 + 0.65 * hair_g) > 0.25) {
                    col = mix_rgbf((RGBf){18, 16, 16}, (RGBf){54, 46, 42}, hair_g * 0.5);
                }
            }

            /* Eye socket & eye */
            double d_eye = sd_ellipse(x, y, eye_x, eye_y, 21.0, 9.5);
            if (d_eye <= 0.0) {
                double iris_d = hypot(x - eye_x, y - eye_y);
                if (iris_d < 7.8) {
                    col = (RGBf){32, 22, 16};
                    if (hypot(x - (eye_x - 2.6), y - (eye_y - 2.6)) < 2.3) {
                        col = (RGBf){252, 252, 252};
                    }
                } else {
                    double corner_s = smoothstep(10.0, 21.0, fabs(x - eye_x)) * 0.35;
                    col = mix_rgbf((RGBf){242, 240, 236}, (RGBf){172, 132, 108}, corner_s);
                }
            } else if (d_eye < 5.0) {
                col = mix_rgbf(col, (RGBf){124, 88, 68}, (1.0 - d_eye / 5.0) * 0.28);
            }
        }

        /* Nose bridge, tip & nostrils */
        if (y >= 402.0 && y <= 508.0) {
            double t_n = (y - 402.0) / 106.0;
            double nw = 9.0 + t_n * 15.0;
            double dx_n = fabs(x - cx);
            if (dx_n <= nw) {
                double bridge_hi = (1.0 - dx_n / nw) * (1.0 - t_n * 0.4);
                double tip_hi = exp(-(pow((y - 494.0) / 15.0, 2.0) + pow((x - cx) / 18.0, 2.0)));
                col = mix_rgbf(col, (RGBf){242, 200, 168}, clamp01(bridge_hi * 0.35 + tip_hi * 0.32));

                if (y > 492.0 && y < 506.0 && fabs(dx_n - 11.5) < 4.8) {
                    col = mix_rgbf(col, (RGBf){82, 54, 40}, 0.72);
                }
            }
        }

        /* Light mustache & lips */
        if (y >= 526.0 && y <= 546.0 && fabs(x - cx) <= 38.0) {
            double m = (1.0 - pow(fabs(x - cx) / 38.0, 2.0)) * (1.0 - fabs(y - 536.0) / 10.0);
            col = mix_rgbf(col, (RGBf){112, 78, 60}, clamp01(m * 0.42));
        }
        if (y >= 554.0 && y <= 574.0 && fabs(x - cx) <= 32.0) {
            double lip = (1.0 - pow(fabs(x - cx) / 32.0, 2.0)) * (1.0 - fabs(y - 564.0) / 10.0);
            double seam = exp(-pow((y - 564.0) / 1.8, 2.0)) * (1.0 - pow(fabs(x - cx) / 28.0, 2.0));
            col = mix_rgbf(col, (RGBf){156, 104, 88}, clamp01(lip * 0.62));
            col = mix_rgbf(col, (RGBf){96, 62, 52}, clamp01(seam * 0.55));
        }
    }

    /* 5. Side-Parted Dark Hair with Fine Strands & Sheen */
    double part_x = cx - 34.0;
    double hair_top = 186.0 + pow((x - part_x) / 155.0, 2.0) * 38.0 +
                      (fbm(x * 0.03, y * 0.03) - 0.5) * 10.0;
    double hair_side_w = 144.0 + 10.0 * sin((y - 200.0) * 0.03);
    if (y >= hair_top && y <= 492.0 && fabs(x - cx) <= hair_side_w) {
        double crown_cut = 296.0 + pow((x - part_x) / 135.0, 2.0) * 44.0;
        double side_cut = 482.0 - pow(fmax(0.0, (fabs(x - cx) - 96.0) / 50.0), 2.0) * 115.0;
        if (y <= crown_cut || y <= side_cut) {
            double strand = vnoise(x * 0.25 + sin((x - part_x) * 0.04) * 4.0, y * 0.08);
            double sheen = 0.5 + 0.5 * cos(((x - part_x) / 130.0) * PI);
            double h_tone = clamp01(strand * 0.65 + sheen * 0.35 + key_l * 0.15);
            col = mix_rgbf((RGBf){12, 13, 17}, (RGBf){52, 56, 66}, h_tone);
        }
    }

    return col;
}

static int write_bmp_24(const char *filename, const RGB8 *img, int w, int h) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Failed to open output BMP file");
        return 0;
    }

    int row_stride = w * 3;
    int padding = (4 - (row_stride % 4)) % 4;
    int pixel_data_size = (row_stride + padding) * h;
    int file_size = 54 + pixel_data_size;

    unsigned char header[54];
    memset(header, 0, sizeof(header));

    header[0] = 'B';
    header[1] = 'M';
    header[2] = (unsigned char)(file_size);
    header[3] = (unsigned char)(file_size >> 8);
    header[4] = (unsigned char)(file_size >> 16);
    header[5] = (unsigned char)(file_size >> 24);
    header[10] = 54;

    header[14] = 40;
    header[18] = (unsigned char)(w);
    header[19] = (unsigned char)(w >> 8);
    header[20] = (unsigned char)(w >> 16);
    header[21] = (unsigned char)(w >> 24);
    header[22] = (unsigned char)(h);
    header[23] = (unsigned char)(h >> 8);
    header[24] = (unsigned char)(h >> 16);
    header[25] = (unsigned char)(h >> 24);
    header[26] = 1;
    header[28] = 24;
    header[34] = (unsigned char)(pixel_data_size);
    header[35] = (unsigned char)(pixel_data_size >> 8);
    header[36] = (unsigned char)(pixel_data_size >> 16);
    header[37] = (unsigned char)(pixel_data_size >> 24);

    fwrite(header, 1, sizeof(header), fp);

    unsigned char pad[3] = {0, 0, 0};
    for (int y = h - 1; y >= 0; y--) {
        for (int x = 0; x < w; x++) {
            RGB8 c = img[y * w + x];
            unsigned char bgr[3] = {c.b, c.g, c.r};
            fwrite(bgr, 1, 3, fp);
        }
        if (padding > 0) {
            fwrite(pad, 1, (size_t)padding, fp);
        }
    }

    fclose(fp);
    return 1;
}

/* Box-filtered downsample so terminal preview preserves fine features */
static RGB8 sample_box(const RGB8 *img, int w, int h, double x0, double x1, double y0, double y1) {
    int ix0 = (int)floor(x0), ix1 = (int)ceil(x1);
    int iy0 = (int)floor(y0), iy1 = (int)ceil(y1);
    if (ix0 < 0) ix0 = 0;
    if (iy0 < 0) iy0 = 0;
    if (ix1 > w) ix1 = w;
    if (iy1 > h) iy1 = h;
    if (ix1 <= ix0) ix1 = ix0 + 1;
    if (iy1 <= iy0) iy1 = iy0 + 1;

    double sum_r = 0.0, sum_g = 0.0, sum_b = 0.0;
    int count = 0;
    for (int y = iy0; y < iy1; y++) {
        for (int x = ix0; x < ix1; x++) {
            RGB8 p = img[y * w + x];
            sum_r += p.r;
            sum_g += p.g;
            sum_b += p.b;
            count++;
        }
    }
    return (RGB8){
        (unsigned char)round(sum_r / count),
        (unsigned char)round(sum_g / count),
        (unsigned char)round(sum_b / count)
    };
}

static void print_utf8_preview(const RGB8 *img, int w, int h) {
    int out_cols = 88;
    int out_rows = 66; /* 66 rows x 2 half-blocks = 132 vertical samples */

    printf("\n");
    for (int r = 0; r < out_rows; r++) {
        double y_top0 = ((r * 2.0) / (out_rows * 2.0)) * h;
        double y_top1 = ((r * 2.0 + 1.0) / (out_rows * 2.0)) * h;
        double y_bot0 = y_top1;
        double y_bot1 = ((r * 2.0 + 2.0) / (out_rows * 2.0)) * h;

        for (int c = 0; c < out_cols; c++) {
            double x0 = ((double)c / out_cols) * w;
            double x1 = ((double)(c + 1) / out_cols) * w;

            RGB8 top = sample_box(img, w, h, x0, x1, y_top0, y_top1);
            RGB8 bot = sample_box(img, w, h, x0, x1, y_bot0, y_bot1);

            /* UTF-8 for U+2580 (UPPER HALF BLOCK '▀'): 0xE2 0x96 0x80 */
            printf("\033[38;2;%d;%d;%dm\033[48;2;%d;%d;%dm\xE2\x96\x80",
                   top.r, top.g, top.b, bot.r, bot.g, bot.b);
        }
        printf("\033[0m\n");
    }
    printf("\n");
}

int main(void) {
    setup_console_utf8_and_ansi();

    RGB8 *canvas = (RGB8 *)malloc((size_t)IMG_W * (size_t)IMG_H * sizeof(RGB8));
    if (!canvas) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    for (int y = 0; y < IMG_H; y++) {
        for (int x = 0; x < IMG_W; x++) {
            RGBf f = render_pixel(x, y);
            canvas[y * IMG_W + x] = (RGB8){
                (unsigned char)round(clamp01(f.r / 255.0) * 255.0),
                (unsigned char)round(clamp01(f.g / 255.0) * 255.0),
                (unsigned char)round(clamp01(f.b / 255.0) * 255.0)
            };
        }
    }

    if (!write_bmp_24("realistic_portrait.bmp", canvas, IMG_W, IMG_H)) {
        free(canvas);
        return 1;
    }

    print_utf8_preview(canvas, IMG_W, IMG_H);
    printf("Saved %dx%d portrait to realistic_portrait.bmp\n", IMG_W, IMG_H);

    free(canvas);
    return 0;
}