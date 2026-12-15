#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registropops.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// Função 8: Leitura do CSV, Criação e Escrita no .bin
//  alterado: agora e a funcionalidade 8 (CREATE TABLE) do trabalho 2
void funcao_CREATEPoPs(char *nomeCSV, char *nomeBin)
{
    FILE *arqCSV, *arqBIN;

    // apagado: idPoPs, idPoPsConectado, velocidade e unidade, o csv_LeLinha agora preenche o Registro direto
    RegistroPoPs registro; // alterado: era o ponteiro Registro *registro, sem uso, agora recebe cada linha do CSV
    CabecalhoPoPs cabecalho;

    // manipulação do arquivo CSV e BIN
    arquivo_Abertura(&arqCSV, nomeCSV, "r");

    // verificação de integridade

    if (arqCSV == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    arquivo_Abertura(&arqBIN, nomeBin, "wb");
    // novo: verifica tambem se o bin abriu
    if (arqBIN == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        arquivo_Close(&arqCSV);
        return;
    }

    // escrita do cabecalho 1
    Inicializa_cabecalhoPoPs(&cabecalho); // alterado: o cabecalho usa a struct, tem 25 bytes, status 0 e lista vazia
    Escrever_CabecalhoPoPs(arqBIN, &cabecalho);

    // leitura do arquivo

    // apagado: removido, encadeamento_pilha e rnn, o Registro ja comeca com esses valores

    char linhaCabecalho[1024]; // alterado: era 100, uma linha maior viraria um registro
    fgets(linhaCabecalho, sizeof(linhaCabecalho), arqCSV);

    while (csv_LeLinha(arqCSV, &registro))
    { // alterado: preenche o Registro direto, sem as variaveis soltas

        // escrita no binario
        registro.tamanhoRegistro = calcula_tamanho_registroPoPs(&registro); // novo: registro de tamanho variavel
        Escrever_registroPoPs(arqBIN, &registro);
        // apagado: as escritas de removido, encadeamento_pilha, idPoPs, idPoPsConectado, velocidade e unidade

        cabecalho.proxByteOffset += tamanho_total_registroPoPs(&registro);
        cabecalho.nroPoPs++;
    }

    cabecalho.status = STATUS_CONSISTENTE;
    arquivo_inicio(arqBIN);
    Escrever_CabecalhoPoPs(arqBIN, &cabecalho);
    // apagado: arquivo_inicio e a escrita campo a campo do cabecalho antigo

    arquivo_Close(&arqCSV);
    arquivo_Close(&arqBIN);
    BinarioNaTela(nomeBin);
    return;
}
