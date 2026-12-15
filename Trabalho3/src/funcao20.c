```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "funcao20.h"
#include "grafo.h"

#define INFINITO LLONG_MAX // representa um vertice que ainda nao foi alcancado

// Calcula as menores distancias a partir da origem usando Dijkstra
// As distancias representam a soma das velocidades em Mbps
// Implementacao simples O(V^2))
static void dijkstra(const Grafo *g, int origem, long long *dist, char *visitado)
{
    for (int i = 0; i < g->numVertices; i++)
    {
        dist[i] = INFINITO;
        visitado[i] = 0;
    }
    dist[origem] = 0;

    for (int passo = 0; passo < g->numVertices; passo++)
    {
        // escolhe o vertice nao visitado com a menor distancia conhecida
        int u = -1;
        for (int i = 0; i < g->numVertices; i++)
        {
            if (!visitado[i] && dist[i] != INFINITO && (u == -1 || dist[i] < dist[u]))
                u = i;
        }

        //nao existem mais vertices alcancaveis
        if (u == -1)
            break;
        visitado[u] = 1;

        // atualiza as distancias dos vizinhos de u
        for (Aresta *a = g->vertices[u].inicio; a != NULL; a = a->prox)
        {
            int v = grafo_BuscaVertice(g, a->idPoPsConectado);
            if (v == -1 || visitado[v])
                continue;

            // de Gbps para Mbps
            long long peso = (long long)(a->velocidade * 1024.0 + 0.5);

            if (dist[u] + peso < dist[v])
                dist[v] = dist[u] + peso;
        }
    }
}

// Func 20: calcula o caminho minimo entre origem e destino passando obrigatoriamente por uma parada
// Como o grafo e nao direcionado, um unico Dijkstra a partir da parada calcula os dois trechos
void funcao_CAMINHO(char *nomeBin, char *campo1, char *nomeBin2, char *campo2, int n)
{
    // os campos usados na juncao devem ser idPoPs
    if (strcmp(campo1, "idPoPs") != 0 || strcmp(campo2, "idPoPs") != 0)
    {
        printf("Falha na execução da funcionalidade.\n");
        return;
    }

    Grafo *g = grafo_Criar(nomeBin, nomeBin2);
    if (g == NULL)
    {
        printf("Falha na execução da funcionalidade.\n");
        return;
    }

    // vetores auxiliares para o calculo das distancias
    long long *dist = malloc(g->numVertices * sizeof(long long) + 1);
    char *visitado = malloc(g->numVertices * sizeof(char) + 1);
    if (dist == NULL || visitado == NULL)
    {
        printf("Falha na execução da funcionalidade.\n");
        free(dist);
        free(visitado);
        grafo_Liberar(g);
        return;
    }

    for (int i = 0; i < n; i++)
    {
        int m, origem, destino, parada;
        scanf("%d %d %d %d", &m, &origem, &destino, &parada);

        // converte os IDs dos PoPs para os indices usados pelo grafo
        int s = grafo_BuscaVertice(g, origem);
        int t = grafo_BuscaVertice(g, destino);
        int p = grafo_BuscaVertice(g, parada);

        long long comprimento = -1;
        // so calcula se os tres PoPs existirem
        if (s != -1 && t != -1 && p != -1)
        {
            dijkstra(g, p, dist, visitado);


            if (dist[s] != INFINITO && dist[t] != INFINITO)
                comprimento = dist[s] + dist[t];
        }

        if (comprimento == -1)
            printf("Comprimento do caminho entre %d e %d parando em %d: -1\n", origem, destino, parada);
        else
            printf("Comprimento do caminho entre %d e %d parando em %d: %lld Mbps\n", origem, destino, parada, comprimento);
    }

    free(dist);
    free(visitado);
    grafo_Liberar(g);
}
```