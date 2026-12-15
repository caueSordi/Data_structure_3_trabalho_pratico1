#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registroconexao.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// funcão 3: busca filtrada sequencial

int funcao_READVALUE(int quantBusca, char *nomeBin)
{
    int quantCampos = 0;
    char aux[20];
    RegistroConexao reg;

    // abertura do arquivo para leitura
    FILE *arqBIN;
    arquivo_Abertura(&arqBIN, nomeBin, "rb");

    for (int i = 0; i < quantBusca; i++)
    {
        int encontrado = 0;
        scanf("%d", &quantCampos);

        char nomeCampo[quantCampos][20];
        char valorCampo[quantCampos][20];

        // lendo os dados de pesquisa
        for (int j = 0; j < quantCampos; j++)
        {
            scanf("%s", nomeCampo[j]);
            if (!strcmp(nomeCampo[j], "unidadeMedida"))
            {
                ScanQuoteString(valorCampo[j]);
            }
            else
            {
                scanf("%s", valorCampo[j]);
            }
        }

        // posicionado o seek apos o cabecalho
        arquivo_PosCabecalho(arqBIN);

        while (Ler_registroConexao(arqBIN, &reg))
        {
            if (reg.removido == REGISTRO_REMOVIDO)
                continue;

            if (registro_SatisfazCriterioConexao(&reg, nomeCampo, valorCampo, quantCampos))
            {
                Imprimir_registroConexao(&reg);

                encontrado = 1;
            }
        }
        printf("\n");
        if (!encontrado)
        {
            printf("Registro inexistente.\n");
        }
    }

    arquivo_Close(&arqBIN);
    return 0;
}
