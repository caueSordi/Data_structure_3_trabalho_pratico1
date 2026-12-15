#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registroconexao.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// Funcao 6: insercao com reaproveitamento de espacos removidos
//(pilha) ou no final do arquivo, quando a pilha esta vazia
int funcao_INSERT(char *nomeBin, int quantBusca)
{
    FILE *arqBin;
    /* "rb+" preserva o conteudo existente; "wb" apagaria o
     * arquivo inteiro */
    arquivo_Abertura(&arqBin, nomeBin, "rb+");

    CabecalhoConexao cab;
    if (!Ler_CabecalhoConexao(arqBin, &cab) || cab.status == STATUS_INCONSISTENTE)
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBin);
        return 1;
    }

    for (int i = 0; i < quantBusca; i++)
    {
        char strId[32], strConect[32], strVelo[32], strUnid[32];

        /* le como texto pra poder tratar "NULO" nos campos
         * numericos tambem, igual csv_LeLinha ja faz na [1] */
        scanf("%s %s %s", strId, strConect, strVelo);
        ScanQuoteString(strUnid);

        RegistroConexao reg;
        reg.removido = REGISTRO_NAO_REMOVIDO;
        reg.encadeamento_pilha = -1;

        reg.IDPoPs = (strcmp(strId, "NULO") == 0) ? VALOR_NULO_INT : atoi(strId);
        reg.IDPoPs_Conectado = (strcmp(strConect, "NULO") == 0) ? VALOR_NULO_INT : atoi(strConect);
        reg.velocidade = (strcmp(strVelo, "NULO") == 0) ? VALOR_NULO_INT : atoi(strVelo);
        reg.unidade_medida = (strUnid[0] == '\0') ? VALOR_NULO_CHAR : strUnid[0];

        int rrnDestino;

        if (cab.topoPilha != -1)
        {
            /* tem espaco removido: reaproveita o TOPO da pilha */
            rrnDestino = cab.topoPilha;

            RegistroConexao removidoAntigo;
            Ler_registro_rrnConexao(arqBin, rrnDestino, &removidoAntigo);
            cab.topoPilha = removidoAntigo.encadeamento_pilha; /* desempilha */

            cab.nroRegRem--;
        }
        else
        {
            /* pilha vazia: escreve no final do arquivo */
            rrnDestino = cab.proxRNN;
            cab.proxRNN++;
            // cab.nroPares++;
        }

        arquivo_Posiciona(arqBin, rrnDestino);
        Escrever_registroConexao(arqBin, &reg);

        // cab.nroPares++;
    }

    fseek(arqBin, 0, SEEK_SET);
    Escrever_CabecalhoConexao(arqBin, &cab);

    fclose(arqBin);
    BinarioNaTela(nomeBin);

    return 0;
}