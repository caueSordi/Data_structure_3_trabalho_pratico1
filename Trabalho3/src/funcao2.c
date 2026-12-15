#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registroconexao.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// Funcao 2:lista todos os registros (todos registros nao excluidos)

int funcao_READ_ALL(char *nomeBin)
{
    // USAR AS FUNCOES DO ARQUVIO.H
    FILE *arqBIN = fopen(nomeBin, "rb");

    // mensagem de erro
    if (arqBIN == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return 1;
    }

    // lê cabecalho
    CabecalhoConexao cab;
    if (!Ler_CabecalhoConexao(arqBIN, &cab))
    {
        printf("Falha no processamento do arquivo.\n");
        return 1;
    }

    if (cab.status == STATUS_INCONSISTENTE)
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        return 1;
    }

    // Ler_Cabecalho já deixouo ponteiro para o inicio ro RRN 0, mas o fseek  deixa isso explicito e protege contra mudanças na leitura do cabecalho
    arquivo_PosCabecalho(arqBIN);

    RegistroConexao reg;
    int encontrado = 0;

    while (Ler_registroConexao(arqBIN, &reg))
    {
        if (reg.removido == REGISTRO_REMOVIDO)
            continue;

        Imprimir_registroConexao(&reg);
        encontrado = 1;
    }
    // Fim da leitura dos registros

    if (!encontrado)
    {
        printf("Registro inexistente\n");
    }

    fclose(arqBIN);
    return 0;
}
