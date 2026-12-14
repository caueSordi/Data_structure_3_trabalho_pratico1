#ifndef FUNCAO12_H
#define FUNCAO12_H


#include "busca.h"

void remove_chaveIdx(RegistroIndice *Idx, int *qtdIdx, int idRem);
void remocao_logica(FILE *ArqBin, RegistroIndice *Idx, int *qtdIdx, CabecalhoPoPs *cab, long long posReg, int tamReg, int id);
void funcao_DELETEPoPs(char *nomeBin, char *nomeIndice, int n); //funcao 12: delete campos

#endif