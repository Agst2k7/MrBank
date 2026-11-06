#include <stdio.h>
#include "UTILIDADES.h"

void limpaBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}