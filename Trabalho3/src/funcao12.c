#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registropops.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// Funcao 12: remocao logica, percorre arquivo e marca REGISTRO_REMOVIDO
void remove_chaveIdx(RegistroIndice *Idx, int *qtdIdx, int idRem)
{
    int esquerda = 0;
    int direita = *qtdIdx - 1;
    int posicao = -1;

    while (esquerda <= direita)
    {
        int meio = esquerda + (direita - esquerda) / 2;
        if (Idx[meio].idPoPs == idRem)
        {
            posicao = meio;
            break;
        }
        else if (Idx[meio].idPoPs < idRem)
        {
            esquerda = meio + 1;
        }
        else
        {
            direita = meio - 1;
        }
    }

    if (posicao != -1)
    {
        for (int i = posicao; i < (*qtdIdx) - 1; i++)
        {
            Idx[i] = Idx[i + 1];
        }
        (*qtdIdx)--;
    }
}

void remocao_logica(FILE *ArqBin, RegistroIndice *Idx, int *qtdIdx, CabecalhoPoPs *cab, long long posReg, int tamReg, int id)
{
    long long anterior = -1;
    long long atual = cab->topoLista;

    // percorre a lista de reomovidos (worst fit)
    while (atual != -1)
    {
        char remAtual;
        int tamAtual;
        long long proxAtual;

        // leitura somentes dos dados necessarios
        arquivo_Posiciona(ArqBin, atual);
        arquivo_LeChar(ArqBin, &remAtual);
        arquivo_LeInt(ArqBin, &tamAtual);
        arquivo_LeLongLong(ArqBin, &proxAtual);

        if (tamAtual <= tamReg)
            break;

        anterior = atual;
        atual = proxAtual;
    }

    // gravacao dos dados
    arquivo_Posiciona(ArqBin, posReg);
    arquivo_EscreveChar(ArqBin, REGISTRO_REMOVIDO);
    arquivo_EscreveInt(ArqBin, tamReg);
    arquivo_EscreveLongLong(ArqBin, atual);
    arquivo_EscreveLixo(ArqBin, tamReg - 13);

    // up no encadeamento
    if (anterior == -1)
    {
        cab->topoLista = posReg;
    }
    else
    {
        arquivo_Posiciona(ArqBin, anterior + 5);
        arquivo_EscreveLongLong(ArqBin, posReg);
    }

    cab->nroPoPs--;
    cab->nroRegRem++;

    // remocao da chave correspond no idx primario
    if (id != VALOR_NULO_INT && Idx != NULL)
    {
        remove_chaveIdx(Idx, qtdIdx, id);
    }
}
void funcao_DELETEPoPs(char *nomeBin, char *nomeIndice, int n)
{

    FILE *arqBIN = fopen(nomeBin, "rb+");
    FILE *arqIdx = fopen(nomeIndice, "rb+");

    if (arqBIN == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    if (arqIdx == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        return;
    }

    CabecalhoPoPs cab;
    char statusIdx;
    if (!Ler_CabecalhoPoPs(arqBIN, &cab) || cab.status == STATUS_INCONSISTENTE || !arquivo_LeChar(arqIdx, &statusIdx) || statusIdx == STATUS_INCONSISTENTE)
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        fclose(arqIdx);
        return;
    }

    // carregando o arquido de indice
    fseek(arqIdx, 0, SEEK_END);
    long long tamArqIdx = arquivo_PosicaoAtual(arqIdx);
    int qtdIdx = (int)((tamArqIdx - 1) / (sizeof(int) + sizeof(long long)));
    RegistroIndice *Idxs = NULL;

    if (qtdIdx > 0)
    {
        Idxs = (RegistroIndice *)malloc(qtdIdx * sizeof(RegistroIndice));
        arquivo_Posiciona(arqIdx, 1);

        // leitura do arquivo
        for (int i = 0; i < qtdIdx; i++)
        {
            arquivo_LeInt(arqIdx, &Idxs[i].idPoPs);
            arquivo_LeLongLong(arqIdx, &Idxs[i].byteOffset);
        }
    }

    // marca arquivo como inconsistente durante a modificacao
    cab.status = STATUS_INCONSISTENTE;
    arquivo_inicio(arqBIN);
    Escrever_CabecalhoPoPs(arqBIN, &cab);

    arquivo_inicio(arqIdx);
    arquivo_EscreveChar(arqIdx, STATUS_INCONSISTENTE);
    fclose(arqIdx);

    // realizando as N buscas
    for (int i = 0; i < n; i++)
    {
        int nCriterios;
        scanf("%d", &nCriterios);

        Criterio criterios[MAX_CRITERIOS];
        for (int j = 0; j < nCriterios; j++)
        {
            scanf("%s", criterios[j].nomeCampo);
            ScanQuoteString(criterios[j].valor);
        }

        long long posicao = TAM_CABECALHO;
        while (posicao < cab.proxByteOffset)
        {
            long long posReg = posicao;
            RegistroPoPs reg;
            arquivo_Posiciona(arqBIN, posReg);
            if (!Ler_registroPoPs(arqBIN, &reg))
                break;

            posicao = posReg + reg.tamanhoRegistro;

            if (reg.removido == REGISTRO_REMOVIDO)
                continue;
            if (!Registro_satisfazPoPs(&reg, criterios, nCriterios))
                continue;
            remocao_logica(arqBIN, Idxs, &qtdIdx, &cab, posReg, reg.tamanhoRegistro, reg.idPoPs);
        }
    }

    cab.status = STATUS_CONSISTENTE;
    arquivo_inicio(arqBIN);
    Escrever_CabecalhoPoPs(arqBIN, &cab);
    fclose(arqBIN);

    // regravando o arqIdx
    arqIdx = fopen(nomeIndice, "wb");
    if (arqIdx == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        free(Idxs);
        return;
    }

    arquivo_EscreveChar(arqIdx, STATUS_CONSISTENTE);
    for (int i = 0; i < qtdIdx; i++)
    {
        arquivo_EscreveInt(arqIdx, Idxs[i].idPoPs);
        arquivo_EscreveLongLong(arqIdx, Idxs[i].byteOffset);
    }

    
    fclose(arqIdx);
    free(Idxs);

    BinarioNaTela(nomeBin);
    BinarioNaTela(nomeIndice);
}