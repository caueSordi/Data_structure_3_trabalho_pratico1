
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registroconexao.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"



// Funcao 4: Busca por RRN, recebe o RRN e calcula a posicao com RRN_posicao
int funcao_SELECT_RRN(char *nomeBin, int RRN)
{
    // abre arquivo
    FILE *arqBIN = fopen(nomeBin, "rb");

    // VERIFICAÇÃO ADICIONADA AQUI:
    if (arqBIN == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return 1;
    }

    CabecalhoConexao cab;
    if (!Ler_CabecalhoConexao(arqBIN, &cab) || cab.status == STATUS_INCONSISTENTE)
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        return 1;
    }

    if (RRN < 0 || RRN >= cab.proxRNN)
    {
        printf("Registro inexistente.\n");
        fclose(arqBIN);
        return 0;
    }

    RegistroConexao reg;
    if (!Ler_registro_rrnConexao(arqBIN, RRN, &reg))
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        return 1;
    }

    if (reg.removido == REGISTRO_REMOVIDO)
    {
        printf("Registro inexistente.\n");
        fclose(arqBIN);
        return 0;
    }

    Imprimir_registroConexao(&reg);
    fclose(arqBIN);
    return 0;
}
