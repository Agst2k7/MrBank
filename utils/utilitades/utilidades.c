#include <stdio.h>
#include "utilidades.h"

void limpabuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}