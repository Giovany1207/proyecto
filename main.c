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
void ClonaPalabras(char* szPalabraLeida, char szPalabrasSugeridas[][TAMTOKEN], int& iNumSugeridas) {
    char palabrabuena[TAMTOKEN];
    
    strcpy_s(palabrabuena, TAMTOKEN, szPalabraLeida);
    LimpiaPalabra(palabrabuena);
    
    if (palabrabuena[0] == '\0') {
        iNumSugeridas = 0;
        return;
    }
    
    int longitud = strlen(palabrabuena);
    iNumSugeridas = 0;
    
    if (longitud >= TAMTOKEN || longitud <= 0) {
        iNumSugeridas = 0;
        return;
    }
    
    // Generar sugerencias por intercambio de letras adyacentes
    for (int i = 0; i < longitud - 1 && iNumSugeridas < MAX_RECO; i++) {
        if (palabrabuena[i] != palabrabuena[i + 1]) {
            char candidata[TAMTOKEN];
            strcpy_s(candidata, TAMTOKEN, palabrabuena);
            char temp = candidata[i];
            candidata[i] = candidata[i + 1];
            candidata[i + 1] = temp;
            
            if (EsPalabraValida(candidata)) {
                strcpy_s(szPalabrasSugeridas[iNumSugeridas], TAMTOKEN, candidata);
                iNumSugeridas++;
            }
        }
    }
}
// Generar sugerencias por inserción de letras
    for (int i = 0; i <= longitud && iNumSugeridas < MAX_RECO; i++) {
        for (int k = 0; k < TAM_ABECEDARIO && iNumSugeridas < MAX_RECO; k++) {
            char candidata[TAMTOKEN] = "";
            
            if (i > 0) {
                strncpy_s(candidata, TAMTOKEN, palabrabuena, i);
            }
            
            candidata[i] = ABECEDARIO[k];
            
            if (i < longitud) {
                strcat_s(candidata, TAMTOKEN, palabrabuena + i);
            }
            
            if (EsPalabraValida(candidata)) {
                strcpy_s(szPalabrasSugeridas[iNumSugeridas], TAMTOKEN, candidata);
                iNumSugeridas++;
            }
        }
    }
    
    // Eliminar duplicados
    for (int i = 0; i < iNumSugeridas - 1; i++) {
        for (int j = i + 1; j < iNumSugeridas; j++) {
            if (strcmp(szPalabrasSugeridas[i], szPalabrasSugeridas[j]) == 0) {
                for (int k = j; k < iNumSugeridas - 1; k++) {
                    strcpy_s(szPalabrasSugeridas[k], TAMTOKEN, szPalabrasSugeridas[k + 1]);
                }
                iNumSugeridas--;
                j--;
            }
        }
    }
    
    // Ordenar alfabéticamente
    if (iNumSugeridas > 1) {
        for (int i = 0; i < iNumSugeridas - 1; i++) {
            for (int j = 0; j < iNumSugeridas - i - 1; j++) {
                if (strcmp(szPalabrasSugeridas[j], szPalabrasSugeridas[j + 1]) > 0) {
                    char temp[TAMTOKEN];
                    strcpy_s(temp, TAMTOKEN, szPalabrasSugeridas[j]);
                    strcpy_s(szPalabrasSugeridas[j], TAMTOKEN, szPalabrasSugeridas[j + 1]);
                    strcpy_s(szPalabrasSugeridas[j + 1], TAMTOKEN, temp);
                }
            }
        }
    }
}
void ListaCandidatas(char szPalabrasSugeridas[][TAMTOKEN], int iNumSugeridas,
    char szPalabras[][TAMTOKEN], int iEstadisticas[],
    int iNumElementos, char szListaFinal[][TAMTOKEN],
    int iPeso[], int& iNumLista) {
    
    iNumLista = 0;
    
    for (int i = 0; i < iNumSugeridas; i++) {
        if (!EsPalabraValida(szPalabrasSugeridas[i])) {
            continue;
        }
        
        for (int j = 0; j < iNumElementos; j++) {
            if (strcmp(szPalabrasSugeridas[i], szPalabras[j]) == 0) {
                strcpy_s(szListaFinal[iNumLista], szPalabrasSugeridas[i]);
                iPeso[iNumLista] = iEstadisticas[j];
                iNumLista++;
                break;
            }
        }
    }
    
    // Ordenar por peso (frecuencia)
    for (int i = 0; i < iNumLista - 1; i++) {
        for (int j = 0; j < iNumLista - i - 1; j++) {
            if (iPeso[j] < iPeso[j + 1]) {
                char tempPalabra[TAMTOKEN];
                strcpy_s(tempPalabra, szListaFinal[j]);
                strcpy_s(szListaFinal[j], szListaFinal[j + 1]);
                strcpy_s(szListaFinal[j + 1], tempPalabra);
                
                int tempPeso = iPeso[j];
                iPeso[j] = iPeso[j + 1];
                iPeso[j + 1] = tempPeso;
            }
        }
    }
}
