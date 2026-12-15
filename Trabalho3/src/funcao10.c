#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registropops.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// Funcao 10:lista todos os registros (todos registros nao excluidos)
//  alterado: agora e a funcionalidade 10 (SELECT) do Trabalho 2

void funcao_READ_ALLPoPs(char *nomeBin)
{
    // USAR AS FUNCOES DO ARQUVIO.H
    FILE *arqBIN = fopen(nomeBin, "rb");

    // mensagem de erro
    if (arqBIN == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    CabecalhoPoPs cab;
    if (!Ler_CabecalhoPoPs(arqBIN, &cab))
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN); // novo: faltava fechar o arquivo
        return;
    }

    if (cab.status != STATUS_CONSISTENTE)
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        return;
    }

    // Ler_Cabecalho já deixouo ponteiro para o inicio ro RRN 0, mas o fseek  deixa isso explicito e protege contra mudanças na leitura do cabecalho
    //  alterado: agora o ponteiro fica no primeiro registro, logo depois dos 25 bytes do cabecalho, nao ha mais RRN @
    arquivo_PosCabecalho(arqBIN);

    RegistroPoPs reg;
    int encontrado = 0;

    while (Ler_registroPoPs(arqBIN, &reg))
    { // alterado: Ler_registro agora le registro variavel e pula para o proximo
        if (reg.removido == REGISTRO_REMOVIDO)
            continue;

        Imprimir_registroPoPs(&reg);
        encontrado = 1;
    }
    // Fim da leitura dos registros

    if (!encontrado)
    {
        printf("Registro inexistente\n");
    }

    fclose(arqBIN);
    return;
}