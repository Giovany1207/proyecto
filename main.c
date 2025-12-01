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
void Diccionario(char* szNombre, char szPalabras[][TAMTOKEN],
    int iEstadisticas[], int& iNumElementos) {
    
    FILE* archivo;
    errno_t err = fopen_s(&archivo, szNombre, "r");
    if (err != 0 || archivo == NULL) {
        iNumElementos = 0;
        return;
    }
    
    char palabra[TAMTOKEN];
    char palabrabuena[TAMTOKEN];
    int contador = 0;
    
    for (int i = 0; i < NUMPALABRAS; i++) {
        szPalabras[i][0] = '\0';
        iEstadisticas[i] = 0;
    }
    
    while (fscanf_s(archivo, "%s", palabra, TAMTOKEN) != EOF && contador < NUMPALABRAS) {
        strcpy_s(palabrabuena, TAMTOKEN, palabra);
        LimpiaPalabra(palabrabuena);
        
        if (palabrabuena[0] == '\0') {
            continue;
        }
        
        int encontrada = -1;
        for (int i = 0; i < contador; i++) {
            if (strcmp(szPalabras[i], palabrabuena) == 0) {
                encontrada = i;
                break;
            }
        }
        
        if (encontrada != -1) {
            iEstadisticas[encontrada]++;
        } else {
            strcpy_s(szPalabras[contador], TAMTOKEN, palabrabuena);
            iEstadisticas[contador] = 1;
            contador++;
        }
    }
    
    fclose(archivo);
    iNumElementos = contador;
}
