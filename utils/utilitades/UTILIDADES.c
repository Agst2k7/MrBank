#include <stdio.h>
#include "UTILIDADES.h"

void limpabuffer(){
    int c;
    while((c=getchar()) != '\0' && c != EOF);
}