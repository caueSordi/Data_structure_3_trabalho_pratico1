#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registropops.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"




// Insere uma chave no vetor de indices mantendo a ordem crescente de idPoPs
// (abre espaco com realloc e empurra para a direita as chaves maiores)
void insere_chaveIdx(RegistroIndice **Idx, int *qtdIdx, int id, long long offset)
{
    *Idx = realloc(*Idx, (*qtdIdx + 1) * sizeof(RegistroIndice));

    int posicao = *qtdIdx;
    // procura a posicao do menor indice ate o momento
    while (posicao > 0 && (*Idx)[posicao - 1].idPoPs > id)
    {
        (*Idx)[posicao] = (*Idx)[posicao - 1];
        posicao--;
    }
    // insercao
    (*Idx)[posicao].idPoPs = id;
    (*Idx)[posicao].byteOffset = offset;
    (*qtdIdx)++;
}

// Grava um registro novo no arquivo de dados usando a estrategia Worst Fit.
// Foi separada de funcao_INSERT para ser reutilizada tambem pelo UPDATE.
// A lista de removidos e ordenada do maior para o menor espaco, entao o
// primeiro da lista (topo) e sempre o maior.
//  - lista vazia ou topo menor que o novo: escreve no fim do arquivo
//  - topo comporta o novo: reaproveita o espaco do topo e o tira da lista
// Em ambos os casos atualiza o cabecalho e o indice.
// Retorna 1 em sucesso e 0 em falha de leitura.
int insere_registro_worst_fit(FILE *arqBIN, CabecalhoPoPs *cab, RegistroPoPs *regNovo, RegistroIndice **Idxs, int *qtdIdx)
{
    RegistroPoPs regTopo;
    int tamNovo = calcula_tamanho_registroPoPs(regNovo);
    int tamTopo = 0;
    long long prox = LISTA_VAZIA;
    long long offsetTopo = cab->topoLista;
    long long offsetInsert;

    // se existe removido, le o topo para saber seu tamanho e o proximo da lista
    if (offsetTopo != LISTA_VAZIA)
    {
        if (!Ler_registro_offsetPoPs(arqBIN, offsetTopo, &regTopo))
        {
            printf("Falha no processamento do arquivo.\n");
            return 0;
        }
        tamTopo = regTopo.tamanhoRegistro;
        prox = regTopo.encadeamento;
    }

    // o registro novo entra como ativo e fora da lista de removidos
    regNovo->removido = REGISTRO_NAO_REMOVIDO;
    regNovo->encadeamento = LISTA_VAZIA;

    // Worst Fit: insere no fim se a lista estiver vazia ou se o maior espaco nao comportar
    if (offsetTopo == LISTA_VAZIA || tamTopo < tamNovo)
    {
        // caso 1: escreve no fim, com o tamanho exato do registro
        offsetInsert = cab->proxByteOffset;
        regNovo->tamanhoRegistro = tamNovo;

        arquivo_Posiciona(arqBIN, offsetInsert);
        Escrever_registroPoPs(arqBIN, regNovo);

        cab->proxByteOffset += tamNovo;
        cab->nroPoPs++;
    }
    else
    {
        // caso 2: reaproveita o espaco do topo (mantem o tamanho dele, a sobra vira '$')
        offsetInsert = offsetTopo;
        regNovo->tamanhoRegistro = tamTopo;

        arquivo_Posiciona(arqBIN, offsetInsert);
        Escrever_registroPoPs(arqBIN, regNovo);

        // o topo da lista passa a ser o proximo removido
        cab->topoLista = prox;
        cab->nroRegRem--;
        cab->nroPoPs++;
    }

    // registros com id nulo nao entram no indice
    if (regNovo->idPoPs != VALOR_NULO_INT)
    {
        insere_chaveIdx(Idxs, qtdIdx, regNovo->idPoPs, offsetInsert);
    }

    return 1;
}

// Funcao 13: insere N registros lidos da entrada padrao
// Fluxo: carrega o indice na memoria, marca binario e indice como inconsistentes,
// insere cada registro com insere_registro_worst_fit e, no fim, regrava
// cabecalho e indice como consistentes.
void funcao_INSERTPoPs(char *nomeBin, char *nomeIdx, int n)
{
    FILE *arqBIN = fopen(nomeBin, "rb+");
    FILE *arqIdx = fopen(nomeIdx, "rb+");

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

    RegistroPoPs reg_aux, reg;
    char nome[TAM_MAX_STRING], pais[TAM_MAX_STRING], sigla[TAM_SIGLA + 1];
    int id, tamNovo, tamTopo;
    long long offsetTopo, prox, offsetInsert;
    // realizando a leitura dos N dados
    for (int i = 0; i < n; i++)
    {

        scanf("%d", &id);
        ScanQuoteString(nome);
        ScanQuoteString(pais);
        ScanQuoteString(sigla);

        // nova estrturua de reg
        // monta o registro com os dados lidos (campo vazio vira nulo)
        Inicializa_registroPoPs(&reg_aux);
        reg_aux.idPoPs = id;
        strcpy(reg_aux.nomePoPs, nome);
        strcpy(reg_aux.nomePais, pais);

        if (sigla[0] != '\0')
        {
            reg_aux.siglaPais[0] = sigla[0];
            reg_aux.siglaPais[1] = (sigla[1] != '\0') ? sigla[1] : VALOR_NULO_CHAR;
        }

        tamNovo = calcula_tamanho_registroPoPs(&reg_aux);
        offsetTopo = cab.topoLista;

        // a escolha do espaco (fim do arquivo ou removido) e feita pela funcao auxiliar
        if (!insere_registro_worst_fit(arqBIN, &cab, &reg_aux, &Idxs, &qtdIdx))
            break;
    }

    // voltando a consistencia
    cab.status = STATUS_CONSISTENTE;
    arquivo_inicio(arqBIN);
    Escrever_CabecalhoPoPs(arqBIN, &cab);
    fclose(arqBIN);

    // regrava o indice inteiro, ja atualizado e ordenado
    arqIdx = fopen(nomeIdx, "wb");
    if (arqIdx == NULL)
    {
        printf("Falha no processamento do arquivo.");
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
    BinarioNaTela(nomeIdx);
}