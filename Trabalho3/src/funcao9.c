#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registropops.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// case 9 Create index
void funcao_CREATE_INDEX(char *nomeBin, char *nomeIndice)
{
    FILE *arqBIN = fopen(nomeBin, "rb");
    if (arqBIN == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    CabecalhoPoPs cab;
    if (!Ler_CabecalhoPoPs(arqBIN, &cab) || cab.status == STATUS_INCONSISTENTE)
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        return;
    }

    RegistroIndice *indices = NULL;
    if (cab.nroPoPs > 0)
    {
        indices = malloc(cab.nroPoPs * sizeof(RegistroIndice));
    }
    int qtdIndices = 0;

    arquivo_PosCabecalho(arqBIN);
    RegistroPoPs reg;
    long long offsetAtual = arquivo_PosicaoAtual(arqBIN);

    // extrai dados ativos do arquivo de dados para o array
    while (Ler_registroPoPs(arqBIN, &reg))
    {
        if (reg.removido != REGISTRO_REMOVIDO && reg.idPoPs != VALOR_NULO_INT)
        {
            if (indices != NULL)
            {
                indices[qtdIndices].idPoPs = reg.idPoPs;
                indices[qtdIndices].byteOffset = offsetAtual;
                qtdIndices++;
            }
        }
        offsetAtual = arquivo_PosicaoAtual(arqBIN);
    }
    fclose(arqBIN);

    // ordena pelo idPoPs crescente
    if (indices != NULL && qtdIndices > 0)
    {
        qsort(indices, qtdIndices, sizeof(RegistroIndice), compara_indice);
    }

    FILE *arqIND = fopen(nomeIndice, "wb");
    if (arqIND == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        if (indices)
            free(indices);
        return;
    }

    char status = '0';
    fwrite(&status, sizeof(char), 1, arqIND);

    // escreve os 12 bytes por registro no indice
    for (int i = 0; i < qtdIndices; i++)
    {
        fwrite(&indices[i].idPoPs, sizeof(int), 1, arqIND);
        fwrite(&indices[i].byteOffset, sizeof(long long), 1, arqIND);
    }

    // fecha atualizando status
    status = '1';
    fseek(arqIND, 0, SEEK_SET);
    fwrite(&status, sizeof(char), 1, arqIND);

    fclose(arqIND);
    fclose(arqBIN);
    if (indices)
        free(indices);

    BinarioNaTela(nomeIndice);
    return;
}
