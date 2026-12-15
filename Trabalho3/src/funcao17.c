#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registropops.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"

void funcao_GRAFO(char *nomeBin, char *campo1, char *nomeBin2, char *campo2)
{
    FILE *arquivo1, *arquivo2;
    // Abertura dos arquivos 1 e 2
    arquivo_Abertura(&arquivo1, nomeBin, "rb");
    if (arquivo1 == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return;
    }
    CabecalhoPoPs cab1;
    Ler_CabecalhoPoPs(arquivo1, &cab1);
    if (cab1.status == '0')
    {
        fclose(arquivo1);
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    arquivo_Abertura(&arquivo2, nomeBin2, "rb");
    if (arquivo2 == NULL)
    {
        fclose(arquivo1);
        printf("Falha no processamento do arquivo.\n");
        return;
    }
    CabecalhoConexao cab2;
    Ler_CabecalhoConexao(arquivo2, &cab2);
    if (cab2.status == '0')
    {
        fclose(arquivo1);
        fclose(arquivo2);
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    // Carregando os registro conforme seus tipos
    int cap1 = 16, qtd1 = 0;
    RegistroPoPs *reg1 = malloc(cap1 * sizeof(RegistroPoPs));
    long long offset = 25; // tamanho do cabecalho do PoPs

    // carregando os registro na RAM
    // Arquivo 1
    while (offset < cab1.proxByteOffset)
    {
        RegistroPoPs aux = {0};
        Ler_registroPoPs(arquivo1, &aux);
        offset +=  aux.tamanhoRegistro;

        if (aux.removido == REGISTRO_REMOVIDO)
        {
            continue;
        }
        // duplica a capacidade
        if (qtd1 == cap1)
        {
            cap1 *= 2;
            reg1 = realloc(reg1, cap1 * sizeof(RegistroPoPs));
        }
        reg1[qtd1++] = aux;
    }

    // leitura do registro tipo Conexao
    int total2 = cab2.proxRNN;
    int qtd2 = 0;
    RegistroConexao *reg2 = malloc(total2 * sizeof(RegistroConexao));

    // carregando os registro na RAM
    for (int i = 0; i < total2; i++)
    {
        RegistroConexao aux2;
        Ler_registroConexao(arquivo2, &aux2);
        if (aux2.removido == REGISTRO_REMOVIDO)
        {
            continue;
        }
        // os reg validos serao armazenados
        reg2[qtd2++] = aux2;
    }

    fclose(arquivo1);
    fclose(arquivo2);

}