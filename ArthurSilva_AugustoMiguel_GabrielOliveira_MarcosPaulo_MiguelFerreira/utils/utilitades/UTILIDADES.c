#include <stdio.h>
#include "UTILIDADES.h"

void limpabuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}