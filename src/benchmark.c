#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <unistd.h>
#include <SDL3/SDL.h>
#include "benchmark.h"
#include "renderer.h"
#include "display.h"
#include "draw.h"

#define BENCH_FRAMES 628   // 0.01 radians per frame: one full rotation
#define WARMUP_FRAMES 10   // not timed, so caches are warm before measuring

static const char *default_models[] = {
    "assets/cube.obj",
    "assets/beetle.obj",
    "assets/cow.obj",
    "assets/teapot.obj",
    "assets/stanford-bunny.obj",
    "assets/horse.obj",
    "assets/max-planck.obj",
};

static int compare_doubles(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

// Model name for the table: the file name without folder or extension
static void model_name(const char *path, char *out, size_t size) {
    const char *base = strrchr(path, '/');
    base = base ? base + 1 : path;
    snprintf(out, size, "%s", base);
    char *dot = strrchr(out, '.');
    if (dot) *dot = '\0';
}

static void add_thousands(int n, char *out, size_t size) {
    if (n >= 1000) snprintf(out, size, "%d,%03d", n / 1000, n % 1000);
    else snprintf(out, size, "%d", n);
}

// Frame the model: move its centre to the origin, then push it back far enough
// that its bounding sphere fits the vertical field of view, with a 15% margin.
static void frame_model(const mesh_t *mesh, mat4_t *center, float *distance) {
    vec3_t lo = mesh->vertices[0], hi = mesh->vertices[0];
    for (int i = 1; i < mesh->vertex_count; i++) {
        vec3_t v = mesh->vertices[i];
        lo.x = fminf(lo.x, v.x); lo.y = fminf(lo.y, v.y); lo.z = fminf(lo.z, v.z);
        hi.x = fmaxf(hi.x, v.x); hi.y = fmaxf(hi.y, v.y); hi.z = fmaxf(hi.z, v.z);
    }
    vec3_t c = vec3_mul(vec3_add(lo, hi), 0.5f);
    float radius = vec3_length(vec3_sub(hi, lo)) * 0.5f;

    *center = mat4_translate(-c.x, -c.y, -c.z);
    *distance = radius / RENDERER_TAN_HALF_FOV * 1.15f;
}

typedef struct {
    char name[64];
    int triangles;
    double average, median, worst;
    bool loaded;
} result_t;

// Renders one model over a full rotation and fills in its timings
static void bench_model(const char *path, mat4_t proj, light_t light, double *times, result_t *r) {
    model_name(path, r->name, sizeof r->name);

    mesh_t mesh;
    r->loaded = mesh_load_obj(&mesh, path) && mesh.vertex_count > 0;
    if (!r->loaded) return;
    r->triangles = mesh.face_count;

    mat4_t center;
    float distance;
    frame_model(&mesh, &center, &distance);
    mat4_t push = mat4_translate(0.0f, 0.0f, distance);
    double frequency = (double)SDL_GetPerformanceFrequency();

    float angle = 0.0f;
    for (int frame = -WARMUP_FRAMES; frame < BENCH_FRAMES; frame++) {
        if (frame == 0) angle = 0.0f;   // the measured rotation starts from 0
        uint64_t start = SDL_GetPerformanceCounter();

        clear(0x000000);
        angle += 0.01f;
        mat4_t world = center;
        world = mat4_mul(mat4_rotate_y(angle), world);
        world = mat4_mul(push, world);
        render_mesh(&mesh, world, proj, light, 0xC8C8C8);

        if (frame >= 0) {
            times[frame] = (double)(SDL_GetPerformanceCounter() - start) / frequency * 1000.0;
        }
    }
    mesh_free(&mesh);

    double total = 0.0;
    for (int i = 0; i < BENCH_FRAMES; i++) total += times[i];
    qsort(times, BENCH_FRAMES, sizeof *times, compare_doubles);
    r->average = total / BENCH_FRAMES;
    r->median = times[BENCH_FRAMES / 2];
    r->worst = times[BENCH_FRAMES - 1];
}

static void print_rule(int width) {
    for (int i = 0; i < width; i++) fputs("─", stdout);
    putchar('\n');
}

int benchmark_run(int argc, char **argv) {
    // Optional --markdown first, then model paths
    bool markdown = argc > 0 && strcmp(argv[0], "--markdown") == 0;
    if (markdown) { argc--; argv++; }

    const char **paths = (const char **)argv;
    int model_count = argc;
    if (model_count == 0) {
        paths = default_models;
        model_count = (int)(sizeof default_models / sizeof default_models[0]);
    }

#ifdef NDEBUG
    const char *build = "release";
#else
    const char *build = "debug";
#endif

    mat4_t proj = renderer_projection();
    light_t light = renderer_default_light();
    double *times = malloc(BENCH_FRAMES * sizeof *times);
    bool live = !markdown && isatty(STDOUT_FILENO);   // progress line only in a terminal
    int failed = 0;

    // Widest model name decides the first column
    int name_w = 5;
    for (int m = 0; m < model_count; m++) {
        char name[64];
        model_name(paths[m], name, sizeof name);
        int len = (int)strlen(name);
        if (len > name_w) name_w = len;
    }
    int table_w = name_w + 2 + 9 + 3 * 11 + 9;

    if (markdown) {
        printf("| Model | Triangles | Average | Median | Worst | Max FPS |\n");
        printf("|---|--:|--:|--:|--:|--:|\n");
    } else {
        printf("\nBenchmark   %d×%d · %d frames per model (one full rotation) · %s build · single thread\n\n",
               WIDTH, HEIGHT, BENCH_FRAMES, build);
        printf("%-*s  %9s  %9s  %9s  %9s  %7s\n", name_w, "Model",
               "Triangles", "Average", "Median", "Worst", "Max FPS");
        print_rule(table_w);
    }

    for (int m = 0; m < model_count; m++) {
        result_t r;
        if (live) {
            char name[64];
            model_name(paths[m], name, sizeof name);
            printf("%-*s  rendering…\r", name_w, name);
            fflush(stdout);
        }
        bench_model(paths[m], proj, light, times, &r);

        char tris[32];
        add_thousands(r.triangles, tris, sizeof tris);
        if (!r.loaded) {
            failed = 1;
            if (markdown) printf("| %s | could not load %s | | | | |\n", r.name, paths[m]);
            else printf("%-*s  could not load %s\033[K\n", name_w, r.name, paths[m]);
        } else if (markdown) {
            printf("| %s | %s | %.2f ms | %.2f ms | %.2f ms | ~%.0f |\n",
                   r.name, tris, r.average, r.median, r.worst, 1000.0 / r.average);
        } else {
            printf("%-*s  %9s  %6.2f ms  %6.2f ms  %6.2f ms  %7.0f%s\n", name_w, r.name, tris,
                   r.average, r.median, r.worst, 1000.0 / r.average, live ? "\033[K" : "");
        }
        fflush(stdout);
    }

    if (!markdown) {
        print_rule(table_w);
        printf("Render time = clear + draw all triangles; copying to a window is not included.\n");
        printf("60 FPS needs under 16.7 ms per frame. Max FPS is based on the average.\n\n");
    }

    free(times);
    return failed;
}
