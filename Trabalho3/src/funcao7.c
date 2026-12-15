#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registroconexao.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// Funcao 7: Atualiza registros baseados em criterios de busca
int funcao_UPDATE(char *nomeBin, int quantBusca)
{
    FILE *arqBIN = fopen(nomeBin, "rb+");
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

    cab.status = '0';
    fseek(arqBIN, 0, SEEK_SET);
    Escrever_CabecalhoConexao(arqBIN, &cab);

    for (int i = 0; i < quantBusca; i++)
    {
        int nCriteriosBusca;
        scanf("%d", &nCriteriosBusca);

        char buscaCampo[5][20];
        char buscaValor[5][20];

        // Lendo criterios de BUSCA
        for (int j = 0; j < nCriteriosBusca; j++)
        {
            scanf("%s", buscaCampo[j]);
            if (strcmp(buscaCampo[j], "unidadeMedida") == 0)
                ScanQuoteString(buscaValor[j]);
            else
                scanf("%s", buscaValor[j]);
        }

        int nCriteriosUpdate;
        scanf("%d", &nCriteriosUpdate);

        char atualizaCampo[5][20];
        char atualizaValor[5][20];

        // Lendo criterios de ATUALIZACAO
        for (int j = 0; j < nCriteriosUpdate; j++)
        {
            scanf("%s", atualizaCampo[j]);
            if (strcmp(atualizaCampo[j], "unidadeMedida") == 0)
                ScanQuoteString(atualizaValor[j]);
            else
                scanf("%s", atualizaValor[j]);
        }

        // Busca sequencial (igual fizemos no DELETE)
        arquivo_PosCabecalho(arqBIN);
        int rrn = 0;

        while (rrn < cab.proxRNN)
        {
            long pos_atual = ftell(arqBIN);
            RegistroConexao reg;

            if (!Ler_registroConexao(arqBIN, &reg))
                break;

            if (reg.removido == REGISTRO_REMOVIDO)
            {
                rrn++;
                continue;
            }

            // REAPROVEITA SUA FUNCAO DE BUSCA (Funcao 3)
            if (registro_SatisfazCriterioConexao(&reg, buscaCampo, buscaValor, nCriteriosBusca))
            {

                // ATUALIZANDO OS CAMPOS
                for (int k = 0; k < nCriteriosUpdate; k++)
                {
                    if (strcmp(atualizaCampo[k], "idPoPs") == 0)
                    {
                        reg.IDPoPs = (strcmp(atualizaValor[k], "NULO") == 0) ? VALOR_NULO_INT : atoi(atualizaValor[k]);
                    }
                    else if (strcmp(atualizaCampo[k], "idPoPsConectado") == 0)
                    {
                        reg.IDPoPs_Conectado = (strcmp(atualizaValor[k], "NULO") == 0) ? VALOR_NULO_INT : atoi(atualizaValor[k]);
                    }
                    else if (strcmp(atualizaCampo[k], "velocidade") == 0)
                    {
                        reg.velocidade = (strcmp(atualizaValor[k], "NULO") == 0) ? VALOR_NULO_INT : atoi(atualizaValor[k]);
                    }
                    else if (strcmp(atualizaCampo[k], "unidadeMedida") == 0)
                    {
                        reg.unidade_medida = (atualizaValor[k][0] == '\0') ? VALOR_NULO_CHAR : atualizaValor[k][0];
                    }
                }

                // Volta e sobrescreve o registro atualizado
                fseek(arqBIN, pos_atual, SEEK_SET);
                Escrever_registroConexao(arqBIN, &reg);
            }
            rrn++;
        }
    }

    cab.status = '1';
    fseek(arqBIN, 0, SEEK_SET);
    Escrever_CabecalhoConexao(arqBIN, &cab);

    fclose(arqBIN);
    BinarioNaTela(nomeBin);
    return 0;
}