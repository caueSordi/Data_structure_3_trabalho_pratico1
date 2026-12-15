#include <string.h>
#include <stdio.h>
#include "funcoes.h"

#define nomeCSV_esperado "conectaPoPs.csv"

int main()
{

    char nomeCSV[50], nomeBin[50], nomeIndice[50], novoarq[50]; // nomeIndice adicionado
    char campo1[50], campo2[50], nomeBin2[50];

    int func = 0, n = 0,RRN = 0, quantBusca = 0, tipoarq;                         // n para quantidade de buscas
    scanf("%d", &func);

    switch (func)
    {
    case 1:
        scanf("%s %s", nomeCSV, nomeBin);
        funcao_CREATE(nomeCSV, nomeBin);
        break;

    case 2:
        scanf("%s", nomeBin);
        funcao_READ_ALL(nomeBin);
        break;

    case 3:
        scanf("%s %d", nomeBin, &quantBusca);
        funcao_READVALUE(quantBusca, nomeBin);
        break;

    case 4:
        scanf("%s %d", nomeBin, &RRN);
        funcao_SELECT_RRN(nomeBin, RRN);
        break;

    case 5:
        scanf("%s", nomeBin);
        funcao_DELETE(nomeBin);
        break;

    case 6:
        scanf("%s %d", nomeBin, &quantBusca);
        funcao_INSERT(nomeBin, quantBusca);
        break;

    case 7:
        scanf("%s %d", nomeBin, &quantBusca);
        funcao_UPDATE(nomeBin, quantBusca);
        break;

    case 8: // alterado: era case 1
        scanf("%s %s", nomeCSV, nomeBin);
        funcao_CREATEPoPs(nomeCSV, nomeBin);
        break;

    // funcionalidade 9 Create_index
    case 9:
        scanf("%s %s", nomeBin, nomeIndice);
        funcao_CREATE_INDEX(nomeBin, nomeIndice);
        break;

    // case 2 modificado para 10
    case 10:
        scanf("%s", nomeBin);
        funcao_READ_ALLPoPs(nomeBin);
        break;

    // case 11
    case 11:
        scanf("%s %s %d", nomeBin, nomeIndice, &n);
        funcao_READVALUEPoPs(nomeBin, nomeIndice, n);
        break;

    case 12:
        scanf("%s %s %d", nomeBin, nomeIndice, &n);
        funcao_DELETEPoPs(nomeBin, nomeIndice, n);
        break;

    case 13:
        scanf("%s %s %d", nomeBin, nomeIndice, &n);
        funcao_INSERTPoPs(nomeBin, nomeIndice, n);
        break;
        
    case 14:
        scanf("%s %s %d", nomeBin, nomeIndice, &n);
        funcao_UPDATEPoPs(nomeBin, nomeIndice, n);
        break;

    case 15:
        scanf("%s %d %s %d", nomeBin, &tipoarq, novoarq, &n);
        funcao_ORDERBY(nomeBin, tipoarq, novoarq, n);
        break;

    case 16:
        scanf("%s %s %s %s", nomeBin,campo1, nomeBin2, campo2);
        funcao_JOIN(nomeBin, campo1, nomeBin2, campo2);
        break;

    case 17:
        scanf("%s %s %s %s", nomeBin,campo1, nomeBin2, campo2);
        funcao_GRAFO(nomeBin, campo1, nomeBin2, campo2);
        break;

    case 18: 
        scanf("%s %s %s %s", nomeBin, campo1, nomeBin2, campo2);
        funcao_CICLOS(nomeBin, campo1, nomeBin2, campo2);
        break;

    case 19: 
        scanf("%s %s %s %s %d", nomeBin, campo1, nomeBin2, campo2, &n);
        funcao_FLUXO(nomeBin, campo1, nomeBin2, campo2, n);
        break;

    case 20: 
        scanf("%s %s %s %s %d", nomeBin, campo1, nomeBin2, campo2, &n);
        funcao_CAMINHO(nomeBin, campo1, nomeBin2, campo2, n);
        break;
    }
    return 0;
}