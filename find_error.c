/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** find_error.c
*/

#include <ctype.h>
#include "my.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

static int is_num(const char *str)
{
    int i = 0;

    if (!str || *str == '\0')
        return 0;
    if (str[i] == '-' || str[i] == '+')
        i++;
    for (; str[i] != '\0'; i++) {
        if (!isdigit(str[i]))
            return 0;
    }
    return 1;
}

static int double_argu(int i, char **av)
{
    if (!(av[i + 1]) || !(av[i + 2]))
        return 84;
    if (!is_num(av[i + 1]) || !is_num(av[i + 2]))
        return 84;
    return 0;
}

static int simple_argu(int i, char **av)
{
    if (!(av[i + 1]))
        return 84;
    if (!is_num(av[i + 1]))
        return 84;
    return 0;
}

static int find_nb_argu(int i, int ac, char **av, int count)
{
    if (strcmp(av[i], "-t") == 0)
        count += 3;
    if (strcmp(av[i], "-z") == 0)
        count += 3;
    if (strcmp(av[i], "-s") == 0)
        count += 2;
    if (strcmp(av[i], "-r") == 0)
        count += 2;
    return count;
}

static int error_in_flag(int i, int ac, char **av)
{
    int error = 0;

    if (strcmp(av[i], "-t") == 0) {
        error = double_argu(i, av);
    }
    if (strcmp(av[i], "-z") == 0) {
        error = double_argu(i, av);
    }
    if (strcmp(av[i], "-s") == 0) {
        error = simple_argu(i, av);
    }
    if (strcmp(av[i], "-r") == 0) {
        error = simple_argu(i, av);
    }
    return error;
}

int find_error(int ac, char **av)
{
    int count = 3;

    for (int i = 0; i < ac; i++)
        count = find_nb_argu(i, ac, av, count);
    if (count != ac || ac > 13 || ac < 5) {
        write(2, "Incorrect argument number", 25);
        return 84;
    }
    if (!is_num(av[1]) || !is_num(av[2])) {
        write(2, "Incorrect argument", 18);
        return 84;
    }
    for (int i = 0; i < ac; i++)
        if (error_in_flag(i, ac, av) == 84) {
            write(2, "Incorrect argument", 18);
            return 84;
        }
    return 0;
}
