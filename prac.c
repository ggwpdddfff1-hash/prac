#include <math.h>
#include <stdio.h>

#define IMAGE_WIDTH 1920
#define IMAGE_HEIGHT 1080

typedef struct {
    float x, y;
} point_f;

typedef struct {
    float r, g, b;
} color;

typedef struct {
    point_f p[4];
    color c;
} cubic_bezier_curve;

point_f bezier(float t, const cubic_bezier_curve *curve) {
    float a = 1 - t;
    float a2 = a * a;
    float a3 = a2 * a;
    float t2 = t * t;
    float t3 = t2 * t;

    point_f res;

    res.x = a3 * curve->p[0].x +
            3 * a2 * t * curve->p[1].x +
            3 * a * t2 * curve->p[2].x +
            t3 * curve->p[3].x;

    res.y = a3 * curve->p[0].y +
            3 * a2 * t * curve->p[1].y +
            3 * a * t2 * curve->p[2].y +
            t3 * curve->p[3].y;

    return res;
}

float dist(point_f a, point_f b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

color get_pixel(point_f p, point_f curve_points[], int n, color curve_color) {
    float min_d = 100000.0f;

    for (int i = 0; i < n; i++) {
        float d = dist(p, curve_points[i]);
        if (d < min_d) min_d = d;
    }

    // простой порог: если близко к кривой → рисуем цвет
    float thickness = 0.01f;

    color bg = {1.0f, 1.0f, 1.0f}; // белый фон

    float t = (min_d < thickness) ? 1.0f : 0.0f;

    color out;
    out.r = bg.r * (1 - t) + curve_color.r * t;
    out.g = bg.g * (1 - t) + curve_color.g * t;
    out.b = bg.b * (1 - t) + curve_color.b * t;

    return out;
}

int main() {
    int SEGMENTS = 100;
    point_f curve_points[100];

    cubic_bezier_curve curve = {
        {
            {0.1f, 0.1f},
            {0.3f, 0.9f},
            {0.6f, 0.1f},
            {0.9f, 0.8f}
        },
        {0.0f, 0.0f, 1.0f} // просто синий цвет
    };

    for (int i = 0; i < SEGMENTS; i++) {
        float t = (float)i / (SEGMENTS - 1);
        curve_points[i] = bezier(t, &curve);
    }

    printf("P3\n%d %d\n255\n", IMAGE_WIDTH, IMAGE_HEIGHT);

    for (int y = 0; y < IMAGE_HEIGHT; y++) {
        for (int x = 0; x < IMAGE_WIDTH; x++) {

            point_f p = {
                (float)x / IMAGE_WIDTH,
                (float)y / IMAGE_HEIGHT
            };

            color c = get_pixel(p, curve_points, SEGMENTS, curve.c);

            int r = (int)(c.r * 255);
            int g = (int)(c.g * 255);
            int b = (int)(c.b * 255);

            printf("%d %d %d\n", r, g, b);
        }
    }

    return 0;
}
