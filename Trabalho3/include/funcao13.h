#ifndef FUNCAO13_H
#define FUNCAO13_H

#include "busca.h"

void insere_chaveIdx(RegistroIndice **Idx, int *qtdIdx, int id, long long offset);
int insere_registro_worst_fit(FILE *arqBIN, CabecalhoPoPs *cab, RegistroPoPs *regNovo, RegistroIndice **Idxs, int *qtdIdx);
void funcao_INSERTPoPs(char *nomeBin, char *nomeIdx, int n);

#endif