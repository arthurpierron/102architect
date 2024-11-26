/*
** EPITECH PROJECT, 2024
** my.h
** File description:
** header file task02
*/
#include <stdarg.h>

#ifndef MY_H
    #define MY_H

double **flag_r(double **result, char **av, int i);
double **multi_matr(double **matr1, double **matr2);
double **flag_s(double **result, char **av, int i);
void matr_on_point(double **matr, char **av);
int find_error(int ac, char **av);

#endif /* MY_H */
