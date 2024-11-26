/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** flag_r_s.c
*/
#include "my.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

double **put_in_rotate(double **matr_rotate, char **av, int i)
{
    double angle_degrees = atof(av[i + 1]);
    double angle_radians = angle_degrees * (3.14159265358979323846 / 180);

    matr_rotate[0][0] = cos(angle_radians);
    matr_rotate[0][1] = -sin(angle_radians);
    matr_rotate[0][2] = 0;
    matr_rotate[1][0] = sin(angle_radians);
    matr_rotate[1][1] = cos(angle_radians);
    matr_rotate[1][2] = 0;
    matr_rotate[2][0] = 0;
    matr_rotate[2][1] = 0;
    matr_rotate[2][2] = 1;
    return matr_rotate;
}

double **flag_r(double **result, char **av, int i)
{
    double **matr_rotate = malloc(3 * sizeof(double *));

    if (!matr_rotate)
        return NULL;
    for (int i = 0; i < 3; i++) {
        matr_rotate[i] = malloc(3 * sizeof(double));
        if (!matr_rotate[i])
            return NULL;
    }
    if (!(av[i + 1]))
        return NULL;
    printf("Rotation by a %d degree angle\n", atoi(av[i + 1]));
    matr_rotate = put_in_rotate(matr_rotate, av, i);
    if (result == NULL)
        return matr_rotate;
    return multi_matr(result, matr_rotate);
}

static double **put_in_reflection(double **matr_reflection, char **av, int i)
{
    double angle_degrees = atof(av[i + 1]);
    double angle_radians = angle_degrees * (3.14159265358979323846 / 180);

    matr_reflection[0][0] = cos(2 * angle_radians);
    matr_reflection[0][1] = sin(2 * angle_radians);
    matr_reflection[0][2] = 0;
    matr_reflection[1][0] = sin(2 * angle_radians);
    matr_reflection[1][1] = -cos(2 * angle_radians);
    matr_reflection[1][2] = 0;
    matr_reflection[2][0] = 0;
    matr_reflection[2][1] = 0;
    matr_reflection[2][2] = 1;
    return matr_reflection;
}

double **flag_s(double **result, char **av, int i)
{
    double **matr_reflection = malloc(3 * sizeof(double *));

    if (!matr_reflection)
        return NULL;
    for (int i = 0; i < 3; i++) {
        matr_reflection[i] = malloc(3 * sizeof(double));
        if (!matr_reflection[i])
            return NULL;
    }
    if (!(av[i + 1]))
        return NULL;
    printf("Reflection over an axis with an inclination angle of %d degrees\n"
    , atoi(av[i + 1]));
    matr_reflection = put_in_reflection(matr_reflection, av, i);
    if (result == NULL)
        return matr_reflection;
    return multi_matr(result, matr_reflection);
}

void matr_on_point(double **matr, char **av)
{
    double transformed[3];
    double point[3] = {atof(av[1]), atof(av[2]), 1};

    for (int i = 0; i < 3; i++) {
        transformed[i] = 0;
        for (int j = 0; j < 3; j++) {
            transformed[i] += matr[i][j] * point[j];
        }
    }
    printf("(%.2f, %.2f) => (%.2f, %.2f)\n", atof(av[1]),
    atof(av[2]), transformed[0], transformed[1]);
}
