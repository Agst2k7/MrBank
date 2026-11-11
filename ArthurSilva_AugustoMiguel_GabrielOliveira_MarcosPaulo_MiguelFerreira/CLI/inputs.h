#ifndef INPUTS_H
#define INPUTS_H

#include <stdio.h>
#include <string.h>

int get_int(int *var);

int get_str(char *var, const int max_size);

int choose_option(int *input, int *arr);

#endif