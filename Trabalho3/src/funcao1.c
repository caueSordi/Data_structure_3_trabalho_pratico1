#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registroconexao.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// Função 1: Leitura do CSV, Criação e Escrita no .bin
int funcao_CREATE(char *nomeCSV, char *nomeBin)
{
    FILE *arqCSV, *arqBIN;

    int idPoPs, idPoPsConectado, velocidade;
    char unidade;


    // manipulação do arquivo CSV e BIN
    // abertura
    arquivo_Abertura(&arqCSV, nomeCSV, "r");
    arquivo_Abertura(&arqBIN, nomeBin, "wb");

    // escrita do cabecalho 1
    char status = '0';
    int topoPilha = -1;
    int proxRNN = 0;
    int nroRegRem = 0;
    int nroPares = 0;

    arquivo_EscreveChar(arqBIN, status);
    arquivo_EscreveInt(arqBIN, topoPilha);
    arquivo_EscreveInt(arqBIN, proxRNN);
    arquivo_EscreveInt(arqBIN, nroRegRem);
    arquivo_EscreveInt(arqBIN, nroPares);

    // verificação de integridade
    if (arqCSV == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return 1;
    }

    // leitura do arquivo

    char removido = '0';
    int encadeamento_pilha = -1;
    int rnn = 0;

    char linhaCabecalho[100];
    fgets(linhaCabecalho, sizeof(linhaCabecalho), arqCSV);

    while (csv_LeLinhaConexao(arqCSV, &idPoPs, &idPoPsConectado, &velocidade, &unidade))
    {

        // escrita no binario
        arquivo_EscreveChar(arqBIN, removido);
        arquivo_EscreveInt(arqBIN, encadeamento_pilha);
        arquivo_EscreveInt(arqBIN, idPoPs);
        arquivo_EscreveInt(arqBIN, idPoPsConectado);
        arquivo_EscreveInt(arqBIN, velocidade);
        arquivo_EscreveChar(arqBIN, unidade);

        proxRNN++;
        nroPares++;
    }

    // reescrita do cabecalho
    arquivo_inicio(arqBIN);

    status = '1';
    arquivo_EscreveChar(arqBIN, status);
    arquivo_EscreveInt(arqBIN, topoPilha);
    arquivo_EscreveInt(arqBIN, proxRNN);
    arquivo_EscreveInt(arqBIN, nroRegRem);
    arquivo_EscreveInt(arqBIN, nroPares);

    arquivo_Close(&arqBIN);
    arquivo_Close(&arqCSV);
    BinarioNaTela(nomeBin);
}
