#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registropops.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"
#include "ordenacao.h"

//funcao que lida melhor com a duplicacao da srting
static char *duplicarStringOrder(const char *str)
{
    if (str == NULL)
        return NULL;
    char *copia = malloc(strlen(str) + 1);
    if (copia != NULL)
        strcpy(copia, str);
    return copia;
}

void funcao_ORDERBY(char *nomeBin1, int tipoarq, char *nomeNovoArq, int n)
{
    campoOrdenacao campoOrd[n];
    // leitura dos campos

    for (int i = 0; i < n; i++)
    {
        scanf("%d %s", &campoOrd[i].numOrd, campoOrd[i].nomeCampo);
    }

    // ordenando os criterios conforme a ordem de entrada
    for (int i = 1; i < n; i++)
    {
        campoOrdenacao chave = campoOrd[i];
        int j = i - 1;

        while (j >= 0 && campoOrd[j].numOrd > chave.numOrd)
        {
            campoOrd[j + 1] = campoOrd[j];
            j--;
        }
        campoOrd[j + 1] = chave;
    }

    //deixa como global pra funcoes de ordenação
    ordenacao_DefineCampos(campoOrd, n);

    // abertura dos arquivos conforme o tipo
    FILE *arqBIN, *arqNovo;
    arquivo_Abertura(&arqBIN, nomeBin1, "rb");
    if (arqBIN == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    if (tipoarq == 1)
    {
        CabecalhoConexao cab1;
        Ler_CabecalhoConexao(arqBIN, &cab1);
        if (cab1.status == '0') //verificação se o arquivo é integro
        {
            fclose(arqBIN);
            printf("Falha no processamento do arquivo.\n");
            return;
        }
        // criando o novo arquivo ebinario
        arquivo_Abertura(&arqNovo, nomeNovoArq, "wb");
        if (arqNovo == NULL)
        {
            printf("Falha no processamento do arquivo.\n");
            fclose(arqBIN);
            return;
        }

        int total = cab1.proxRNN;
        int qtd = 0;
        RegistroConexao *reg1 = malloc(total * sizeof(RegistroConexao));

        // carregando os registro na RAM
        for (int i = 0; i < total; i++)
        {
            RegistroConexao aux;

            Ler_registroConexao(arqBIN, &aux);
            if (aux.removido == REGISTRO_REMOVIDO)
            {
                continue;
            }
            // os reg validos serao armazenados
            reg1[qtd++] = aux;
            
        }

        // ordenando o registro
        quicksort(reg1, qtd, sizeof(RegistroConexao), comparaRegistroConexao);

        // montando o novo cabecalho
        CabecalhoConexao novo;
        novo.status = '0';
        novo.topoPilha = -1;
        novo.proxRNN = qtd;
        novo.nroRegRem = 0;
        novo.nroPares = cab1.nroPares;

        // escrita no novo arquivo
        Escrever_CabecalhoConexao(arqNovo, &novo);
        for (int i = 0; i < qtd; i++)
        {
            reg1[i].removido = '0';
            reg1[i].encadeamento_pilha = -1;
            Escrever_registroConexao(arqNovo, &reg1[i]);
        }

        //escreveno o cabecalho integro
        novo.status = '1';
        fseek(arqNovo, 0, SEEK_SET);
        Escrever_CabecalhoConexao(arqNovo, &novo);

        //libera a memoria
        free(reg1);
    }
    else
    {
        CabecalhoPoPs cab2;
        Ler_CabecalhoPoPs(arqBIN, &cab2);
        if (cab2.status == '0') //verificação de integridade
        {
            fclose(arqBIN);
            printf("Falha no processamento do arquivo.\n");
            return;
        }
        // criando o novo arquivo ebinario
        arquivo_Abertura(&arqNovo, nomeNovoArq, "wb");
        if (arqNovo == NULL)
        {
            printf("Falha no processamento do arquivo.\n");
            fclose(arqBIN);
            return;
        }

        int capacidade = 16;
        int qtd = 0;
        RegistroPoPs *reg2 = malloc(capacidade * sizeof(RegistroPoPs));
        long long offset = TAM_CABECALHO2;
        
        // carregando os registro na RAM
        while (offset < cab2.proxByteOffset)
        {
            RegistroPoPs aux;
            Ler_registroPoPs(arqBIN, &aux);

            offset += tamanho_total_registroPoPs(&aux);

            if (aux.removido == REGISTRO_REMOVIDO) continue;
            
            if (qtd == capacidade)
            {
                capacidade *= 2;
                reg2 = realloc(reg2, capacidade * sizeof(RegistroPoPs)); 
            }
            reg2[qtd++] = aux;
        }

        // ordenando o registro PoPs
        quicksort(reg2, qtd, sizeof(RegistroPoPs), comparaRegistroPoPs);

        // montando o novo cabecalho
        CabecalhoPoPs novo;
        novo.status = '0';
        novo.topoLista = -1;
        novo.nroRegRem = 0;
        novo.nroPoPs = qtd;
        novo.proxByteOffset = TAM_CABECALHO2;

        // escrita no novo arquivo
        Escrever_CabecalhoPoPs(arqNovo, &novo);

        for (int i = 0; i < qtd; i++)
        {
            reg2[i].removido = '0';
            reg2[i].encadeamento = -1;
            reg2[i].tamanhoRegistro = calcula_tamanho_registroPoPs(&reg2[i]);

            Escrever_registroPoPs(arqNovo, &reg2[i]);
            novo.proxByteOffset += tamanho_total_registroPoPs(&reg2[i]);
        }

        //escrevendo que o arquivo é integro
        novo.status = '1';
        fseek(arqNovo, 0, SEEK_SET);
        Escrever_CabecalhoPoPs(arqNovo, &novo);

        //liberando a memoria utilizada
        free(reg2);
    }

    //fechamento do arquivo
    fclose(arqBIN);
    fclose(arqNovo);

    //impressao do tamanho na tela
    BinarioNaTela(nomeNovoArq);
    return;
}