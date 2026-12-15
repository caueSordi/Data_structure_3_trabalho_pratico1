
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "funcao18.h"
#include "grafo.h"

// Percorre os caminhos possiveis e conta os ciclos simples
static void dfsContarCiclos(const Grafo *g, int origem, int atual,
                            int primeiro, int profundidade,
                            int *visitado, long long *quantidade)
{
    Aresta *aresta = g->vertices[atual].inicio;

    while (aresta != NULL)
    {
        int vizinho = grafo_BuscaVertice(g, aresta->idPoPsConectado);

        if (vizinho == origem)
        {
            // Conta o ciclo apenas em uma das duas orientacoes
            if (profundidade >= 3 && primeiro < atual)
                (*quantidade)++;
        }
        else if (vizinho > origem && !visitado[vizinho])
        {
            visitado[vizinho] = 1;

            dfsContarCiclos(g, origem, vizinho, primeiro,
                            profundidade + 1, visitado, quantidade);

            visitado[vizinho] = 0;
        }

        aresta = aresta->prox;
    }
}

// Determina a quantidade de ciclos simples do grafo
void funcao_CICLOS(char *nomeBin, char *campo1, char *nomeBin2, char *campo2)
{
    Grafo *g;
    int *visitado;
    long long quantidade = 0;

    // Verifica os campos utilizados na juncao
    if (strcmp(campo1, "idPoPs") != 0 ||
        strcmp(campo2, "idPoPs") != 0)
    {
        printf("Falha na execução da funcionalidade.\n");
        return;
    }

    g = grafo_Criar(nomeBin, nomeBin2);

    if (g == NULL)
    {
        printf("Falha na execução da funcionalidade.\n");
        return;
    }

    visitado = calloc(g->numVertices > 0 ? g->numVertices : 1,
                      sizeof(int));

    if (visitado == NULL)
    {
        printf("Falha na execução da funcionalidade.\n");
        grafo_Liberar(g);
        return;
    }

    // Cada ciclo e iniciado pelo seu menor vertice
    for (int i = 0; i < g->numVertices; i++)
    {
        Aresta *aresta = g->vertices[i].inicio;

        visitado[i] = 1;

        while (aresta != NULL)
        {
            int vizinho = grafo_BuscaVertice(g, aresta->idPoPsConectado);

            if (vizinho > i && !visitado[vizinho])
            {
                visitado[vizinho] = 1;

                dfsContarCiclos(g, i, vizinho, vizinho, 2,
                                visitado, &quantidade);

                visitado[vizinho] = 0;
            }

            aresta = aresta->prox;
        }

        visitado[i] = 0;
    }

    printf("Quantidade de ciclos: %lld\n", quantidade);

    free(visitado);
    grafo_Liberar(g);
}
