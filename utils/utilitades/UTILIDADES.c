#include <stdio.h>
#include "UTILIDADES.h"

void limpaBuffer() {
    int charac;
    while ((charac = getchar()) != '\n' && charac != EOF);
}