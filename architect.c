/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** architect.c
*/
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "my.h"

double **multi_matr(double **matr1, double **matr2)
{
    int l = 0;
    int j = 0;
    double **matr_final = malloc(3 * sizeof(double *));

    if (!matr_final)
        return NULL;
    for (int i = 0; i < 3; i++)
        matr_final[i] = malloc(3 * sizeof(double));
    for (int idx = 0; idx < 9; idx++) {
        l = idx / 3;
        j = idx % 3;
        matr_final[l][j] = 0;
        for (int k = 0; k < 3; k++)
            matr_final[l][j] += matr2[l][k] * matr1[k][j];
    }
    return matr_final;
}

static double **put_in_trans(double **matr_trans, char **av, int i)
{
    matr_trans[0][0] = 1;
    matr_trans[0][1] = 0;
    matr_trans[0][2] = atoi(av[i + 1]);
    matr_trans[1][0] = 0;
    matr_trans[1][1] = 1;
    matr_trans[1][2] = atoi(av[i + 2]);
    matr_trans[2][0] = 0;
    matr_trans[2][1] = 0;
    matr_trans[2][2] = 1;
    return matr_trans;
}

static double **flag_t(double **result, char **av, int i)
{
    double **matr_trans = malloc(3 * sizeof(double *));

    if (!matr_trans)
        return NULL;
    for (int i = 0; i < 3; i++) {
        matr_trans[i] = malloc(3 * sizeof(double));
        if (!matr_trans[i])
            return NULL;
    }
    if (!(av[i + 1]) || !(av[i + 2]))
        return NULL;
    printf("Translation along vector (%d, %d)\n", atoi(av[i + 1]),
    atoi(av[i + 2]));
    matr_trans = put_in_trans(matr_trans, av, i);
    if (result == NULL)
        return matr_trans;
    return multi_matr(result, matr_trans);
}

static double **put_in_scale(double **matr_scale, char **av, int i)
{
    matr_scale[0][0] = atoi(av[i + 1]);
    matr_scale[0][1] = 0;
    matr_scale[0][2] = 0;
    matr_scale[1][0] = 0;
    matr_scale[1][1] = atoi(av[i + 2]);
    matr_scale[1][2] = 0;
    matr_scale[2][0] = 0;
    matr_scale[2][1] = 0;
    matr_scale[2][2] = 1;
    return matr_scale;
}

double **flag_z(double **result, char **av, int i)
{
    double **matr_scale = malloc(3 * sizeof(double *));

    if (!matr_scale)
        return NULL;
    for (int i = 0; i < 3; i++) {
        matr_scale[i] = malloc(3 * sizeof(double));
        if (!matr_scale[i])
            return NULL;
    }
    printf("Scaling by factors %d and %d\n", atoi(av[i + 1]),
    atoi(av[i + 2]));
    matr_scale = put_in_scale(matr_scale, av, i);
    if (result == NULL)
        return matr_scale;
    return multi_matr(result, matr_scale);
}

double **find_flag(int i, char **av, double **result)
{
    if (strcmp(av[i], "-t") == 0)
        result = flag_t(result, av, i);
    if (strcmp(av[i], "-z") == 0)
        result = flag_z(result, av, i);
    if (strcmp(av[i], "-r") == 0)
        result = flag_r(result, av, i);
    if (strcmp(av[i], "-s") == 0)
        result = flag_s(result, av, i);
    return result;
}

void display_matr(double **result, int i)
{
    for (int j = 0; j < 3; j++) {
        if (i == 2 && j == 2) {
            printf("%.2f", result[i][j]);
        } else {
            printf("%.2f\t", result[i][j]);
        }
    }
    printf("\n");
}

int main(int ac, char **av)
{
    double **result = NULL;

    if (find_error(ac, av) == 84)
        return 84;
    for (int i = 0; i < ac; i++) {
        result = find_flag(i, av, result);
    }
    if (result == NULL)
        return 84;
    for (int i = 0; i < 3; i++)
        display_matr(result, i);
    matr_on_point(result, av);
    for (int i = 0; i < 3; i++)
        free(result[i]);
    free(result);
    return 0;
}
