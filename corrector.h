#ifndef CORRECTOR_H
#define CORRECTOR_H

#define TAMTOKEN 50
#define NUMPALABRAS 70000

// Funciones publicas para el proyecto
void Diccionario(
    char* szNombre,
    char szPalabras[][TAMTOKEN],
    int iEstadisticas[],
    int& iNumElementos);

void ClonaPalabras(
    char* szPalabraLeida,
    char szPalabrasSugeridas[][TAMTOKEN],
    int& iNumSugeridas);

void ListaCandidatas(
    char szPalabrasSugeridas[][TAMTOKEN],
    int iNumSugeridas,
    char szPalabras[][TAMTOKEN],
    int iEstadisticas[],
    int iNumElementos,
    char szListaFinal[][TAMTOKEN],
    int iPeso[],
    int& iNumLista);

#endif
