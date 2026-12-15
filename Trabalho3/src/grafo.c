#include <stdlib.h>
#include <string.h>

#include "grafo.h"
#include "registropops.h"
#include "registroconexao.h"
#include "arquivos.h"
#include "ordenacao.h"

// aplicando busca binária utilzaindo o tipo ded ado vertice
static int buscaBinariaVertice(const Vertice *vertices, int n, int idBuscado)
{
    int esq = 0, dir = n - 1;

    while (esq <= dir)
    {
        int meio = esq + (dir - esq) / 2;

        if (vertices[meio].idPoPs == idBuscado)
            return meio;
        if (vertices[meio].idPoPs < idBuscado)
            esq = meio + 1;
        else
            dir = meio - 1;
    }

    return -1;
}

int grafo_BuscaVertice(const Grafo *g, int idBuscado)
{
    if (g == NULL)
        return -1;
    return buscaBinariaVertice(g->vertices, g->numVertices, idBuscado);
}

//percorre a aresta e insere ordenado
static void inserirArestaOrdenada(Vertice *v, int idDestino, double velocidadeGbps)
{
    Aresta *atual = v->inicio;
    Aresta *anterior = NULL;

    while (atual != NULL && atual->idPoPsConectado < idDestino)
    {
        anterior = atual;
        atual = atual->prox;
    }

    // Evita aresta duplicada
    if (atual != NULL && atual->idPoPsConectado == idDestino)
        return;

    Aresta *nova = malloc(sizeof(Aresta));
    if (nova == NULL)
        return;

    nova->idPoPsConectado = idDestino;
    nova->velocidade = velocidadeGbps;
    nova->prox = atual;

    if (anterior == NULL)
        v->inicio = nova;
    else
        anterior->prox = nova;
}

static char *duplicarString(const char *str)
{
    if (str == NULL)
        return NULL;
    char *copia = malloc(strlen(str) + 1); //aloca corretamente, sem deixar lixo passar
    if (copia != NULL)
        strcpy(copia, str);
    return copia;
}

//criacao do grafo
Grafo *grafo_Criar(const char *nomeBinPoPs, const char *nomeBinConexao)
{
    FILE *arquivo1, *arquivo2;

    //validação do arquivo 1 (PoPs)
    arquivo_Abertura(&arquivo1, (char *)nomeBinPoPs, "rb");
    if (arquivo1 == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return NULL;
    }
    CabecalhoPoPs cab1;
    Ler_CabecalhoPoPs(arquivo1, &cab1);
    if (cab1.status == '0')
    {
        fclose(arquivo1);
        printf("Falha no processamento do arquivo.\n");
        return NULL;
    }

    //validação do arquivo 2 (Conexões)
    arquivo_Abertura(&arquivo2, (char *)nomeBinConexao, "rb");
    if (arquivo2 == NULL)
    {
        fclose(arquivo1);
        printf("Falha no processamento do arquivo.\n");
        return NULL;
    }
    CabecalhoConexao cab2;
    Ler_CabecalhoConexao(arquivo2, &cab2);
    if (cab2.status == '0')
    {
        fclose(arquivo1);
        fclose(arquivo2);
        printf("Falha no processamento do arquivo.\n");
        return NULL;
    }

    //carregando registros  PoPs até o fim físico do arquivo
    int cap1 = 16, qtd1 = 0;
    RegistroPoPs *reg1 = malloc(cap1 * sizeof(RegistroPoPs));

    fseek(arquivo1, 0, SEEK_END);
    long long tamArquivo1 = ftell(arquivo1);
    fseek(arquivo1, 25, SEEK_SET);

    while (ftell(arquivo1) < tamArquivo1)
    {
        RegistroPoPs aux = {0};
        Ler_registroPoPs(arquivo1, &aux);

        if (aux.removido == REGISTRO_REMOVIDO)
            continue;

        if (qtd1 == cap1)
        {
            cap1 *= 2;
            reg1 = realloc(reg1, cap1 * sizeof(RegistroPoPs));
        }
        reg1[qtd1++] = aux;
    }

    //carrega todos os registros ativos de Conexão
    int total2 = cab2.proxRNN;
    int qtd2 = 0;
    RegistroConexao *reg2 = malloc(total2 * sizeof(RegistroConexao));

    for (int i = 0; i < total2; i++)
    {
        RegistroConexao aux2;
        Ler_registroConexao(arquivo2, &aux2);

        if (aux2.removido == REGISTRO_REMOVIDO)
            continue;

        reg2[qtd2++] = aux2;
    }

    //fechamento dos arquivos
    fclose(arquivo1);
    fclose(arquivo2);

    //ordenacao 
    campoOrdenacao critPoPs;
    strcpy(critPoPs.nomeCampo, "idPoPs");
    critPoPs.numOrd = 1;
    ordenacao_DefineCampos(&critPoPs, 1);
    quicksort(reg1, qtd1, sizeof(RegistroPoPs), comparaRegistroPoPs);

    campoOrdenacao critCon[2];
    strcpy(critCon[0].nomeCampo, "idPoPs");
    critCon[0].numOrd = 1;
    strcpy(critCon[1].nomeCampo, "idPoPsConectado");
    critCon[1].numOrd = 2;

    //define os parametros globais e aplica o quicksort
    ordenacao_DefineCampos(critCon, 2);
    quicksort(reg2, qtd2, sizeof(RegistroConexao), comparaRegistroConexao);

    //criacao do vetor de vértices (ordenado por idPoPs)
    Grafo *g = malloc(sizeof(Grafo));
    g->numVertices = qtd1;
    g->vertices = malloc(qtd1 * sizeof(Vertice));

    for (int i = 0; i < qtd1; i++)
    {   
        //copia os dados 
        g->vertices[i].idPoPs = reg1[i].idPoPs;
        g->vertices[i].nomePoPs = duplicarString(reg1[i].nomePoPs);
        g->vertices[i].nomePais = duplicarString(reg1[i].nomePais);
        strncpy(g->vertices[i].siglaPais, reg1[i].siglaPais, 2);
        g->vertices[i].siglaPais[2] = '\0';
        g->vertices[i].inicio = NULL;
    }

    //insere as arestas não direcionadas (bidirecionais)
    for (int i = 0; i < qtd2; i++)
    {
        if (reg2[i].velocidade == -1)
            continue;

        double velGbps = (double)reg2[i].velocidade;
        if (reg2[i].unidade_medida == 'M')
        {
            velGbps = velGbps / 1024.0;
        }

        int idA = reg2[i].IDPoPs;
        int idB = reg2[i].IDPoPs_Conectado;

        //aplicacao da busca binaria
        int idxA = buscaBinariaVertice(g->vertices, g->numVertices, idA);
        int idxB = buscaBinariaVertice(g->vertices, g->numVertices, idB);

        if (idxA != -1 && idxB != -1)
        {
            inserirArestaOrdenada(&g->vertices[idxA], idB, velGbps);
            inserirArestaOrdenada(&g->vertices[idxB], idA, velGbps);
        }
    }

    //libera a memoria
    free(reg1);
    free(reg2);

    return g;
}

//imprime os dados conforme o solicitado
void grafo_Imprimir(const Grafo *g)
{
    if (g == NULL)
        return;

    for (int i = 0; i < g->numVertices; i++)
    {
        Vertice v = g->vertices[i];
        Aresta *aresta = v.inicio;

        //imprime vértices que possuem pelo menos uma aresta
        if (aresta == NULL)
            continue;
        printf("%d ", v.idPoPs);

        if (v.nomePoPs != NULL && v.nomePoPs[0] != '\0')
            printf("%s ", v.nomePoPs);
        else
            printf("NULO ");

        if (v.nomePais != NULL && v.nomePais[0] != '\0')
            printf("%s ", v.nomePais);
        else
            printf("NULO ");

        if (v.siglaPais[0] != '$' && v.siglaPais[0] != '\0')
            printf("%s", v.siglaPais);
        else
            printf("NULO");

        while (aresta != NULL)
        {
            int velMbps = (int)(aresta->velocidade * 1024.0 + 0.5);
            printf(" %d %d Mbps", aresta->idPoPsConectado, velMbps);
            aresta = aresta->prox;
        }
        printf("\n");
    }
}

//funcao que libera a memoria tuilizada na estrutura grafo
void grafo_Liberar(Grafo *g)
{
    if (g == NULL)
        return;

    for (int i = 0; i < g->numVertices; i++)
    {
        Aresta *atual = g->vertices[i].inicio;
        while (atual != NULL)
        {
            Aresta *prox = atual->prox;
            free(atual);
            atual = prox;
        }
        free(g->vertices[i].nomePoPs);
        free(g->vertices[i].nomePais);
    }

    free(g->vertices);
    free(g);
}