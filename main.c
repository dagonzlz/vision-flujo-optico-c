#include <math.h>
#include <stdio.h>

typedef struct { double x, y, z; } Vec3;
typedef struct { double u, v; } Point2;

static Vec3 add(Vec3 a, Vec3 b)
{
    return (Vec3){a.x + b.x, a.y + b.y, a.z + b.z};
}

static Vec3 subtract(Vec3 a, Vec3 b)
{
    return (Vec3){a.x - b.x, a.y - b.y, a.z - b.z};
}

/* Active rotations about X, then Y, then Z, in the camera frame. */
static Vec3 rotate(Vec3 p, Vec3 degrees)
{
    const double to_rad = acos(-1.0) / 180.0;
    double x = degrees.x * to_rad, y = degrees.y * to_rad, z = degrees.z * to_rad;
    Vec3 about_x = {p.x, p.y * cos(x) - p.z * sin(x), p.y * sin(x) + p.z * cos(x)};
    Vec3 about_y = {
        about_x.x * cos(y) + about_x.z * sin(y), about_x.y,
        -about_x.x * sin(y) + about_x.z * cos(y)
    };
    return (Vec3){
        about_y.x * cos(z) - about_y.y * sin(z),
        about_y.x * sin(z) + about_y.y * cos(z), about_y.z
    };
}

static Vec3 move(Vec3 point, Vec3 pivot, Vec3 angles, Vec3 translation)
{
    return add(add(pivot, translation), rotate(subtract(point, pivot), angles));
}

static int project(Vec3 point, double focal, Point2 *out)
{
    if (!isfinite(point.z) || point.z <= 0.0) return 0;
    out->u = focal * (point.x / point.z);
    out->v = focal * (point.y / point.z);
    return isfinite(out->u) && isfinite(out->v);
}

static int read_vec(FILE *in, Vec3 *out)
{
    return fscanf(in, "%lf %lf %lf", &out->x, &out->y, &out->z) == 3
        && isfinite(out->x) && isfinite(out->y) && isfinite(out->z);
}

int main(int argc, char **argv)
{
    Vec3 pivot, initial, first_angles, first_translation, second_angles, second_translation;
    Point2 before, after;
    double focal;
    if (argc != 2) {
        fprintf(stderr, "Uso: %s entrada.txt\n", argv[0]);
        return 1;
    }
    FILE *in = fopen(argv[1], "r");
    if (!in) {
        perror(argv[1]);
        return 1;
    }
    int valid = fscanf(in, "%lf", &focal) == 1 && isfinite(focal) && focal > 0.0
        && read_vec(in, &pivot) && read_vec(in, &initial)
        && read_vec(in, &first_angles) && read_vec(in, &first_translation)
        && read_vec(in, &second_angles) && read_vec(in, &second_translation);
    fclose(in);
    if (!valid) {
        fputs("Entrada inválida. Consultá el formato en el README.\n", stderr);
        return 1;
    }
    Vec3 after_first = move(initial, pivot, first_angles, first_translation);
    Vec3 after_second = move(after_first, add(pivot, first_translation),
                             second_angles, second_translation);
    if (!project(initial, focal, &before) || !project(after_second, focal, &after)) {
        fputs("La proyección requiere puntos válidos delante de la cámara.\n", stderr);
        return 1;
    }
    printf("Punto después del primer movimiento (cm): %.6f %.6f %.6f\n",
           after_first.x, after_first.y, after_first.z);
    printf("Punto después del segundo movimiento (cm): %.6f %.6f %.6f\n",
           after_second.x, after_second.y, after_second.z);
    printf("Proyección inicial (cm): %.6f %.6f\n", before.u, before.v);
    printf("Proyección final (cm): %.6f %.6f\n", after.u, after.v);
    printf("Desplazamiento aparente (cm): %.6f %.6f\n",
           after.u - before.u, after.v - before.v);
    return 0;
}
