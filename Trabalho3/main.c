#include <string.h>
#include <stdio.h>
#include "funcoes.h"

int main()
{

    char nomeCSV[50], nomeBin[50], nomeIndice[50]; // nomeIndice adicionado
    int func = 0, n = 0;                           // n para quantidade de buscas
    scanf("%d", &func);

    switch (func)
    {
    case 1:
        scanf("%s %s", nomeCSV, nomeBin);
        if (!strcmp(nomeCSV, nomeCSV_esperado))
        {
            funcao_CREATE(nomeCSV, nomeBin);
        }
        else
        {
            printf("Falha no processamento do arquivo.\n");
        }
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
        funcao_CREATE(nomeCSV, nomeBin);
        break;

    // funcionalidade 9 Create_index
    case 9:
        scanf("%s %s", nomeBin, nomeIndice);
        funcao_CREATE_INDEX(nomeBin, nomeIndice);
        break;

    // case 2 modificado para 10
    case 10:
        scanf("%s", nomeBin);
        funcao_READ_ALL(nomeBin);
        break;

    // case 11
    case 11:
        scanf("%s %s %d", nomeBin, nomeIndice, &n);
        funcao_READVALUE(nomeBin, nomeIndice, n);
        break;

    case 12:
        scanf("%s %s %d", nomeBin, nomeIndice, &n);
        funcao_DELETE(nomeBin, nomeIndice, n);
        break;

    case 13:
        scanf("%s %s %d", nomeBin, nomeIndice, &n);
        funcao_INSERT(nomeBin, nomeIndice, n);
        break;
    case 14:
        scanf("%s %s %d", nomeBin, nomeIndice, &n);
        funcao_UPDATE(nomeBin, nomeIndice, n);
        break;
    }

    return 0;
}