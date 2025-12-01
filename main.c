#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "corrector.h"

#define MAX_RECO 2000
#define TAM_ABECEDARIO (sizeof(ABECEDARIO)/sizeof(ABECEDARIO[0]))
const char ABECEDARIO[] = {
    'a','b','c','d','e','f','g','h','i','j','k','l','m',
    'n','ñ','o','p','q','r','s','t','u','v','w','x','y','z',
    'á','é','í','ó','ú'
};

void LimpiaPalabra(char* palabra) {
    int i = 0, j = 0;
    while (palabra[i]) {
        if (palabra[i] != '(' && palabra[i] != ')' &&
            palabra[i] != '[' && palabra[i] != ']' &&
            palabra[i] != ',' && palabra[i] != ' ') {
            palabra[j++] = tolower((unsigned char)palabra[i]);
        }
        i++;
    }
    palabra[j] = '\0';
}

int EsPalabraValida(const char* palabra) {
    if (palabra[0] == '\0') return 0;
    
    for (int i = 0; palabra[i]; i++) {
        if (palabra[i] == '(' || palabra[i] == ')' ||
            palabra[i] == '[' || palabra[i] == ']' ||
            palabra[i] == ',' || palabra[i] == ' ') {
            return 0;
        }
    }
    return 1;
}
