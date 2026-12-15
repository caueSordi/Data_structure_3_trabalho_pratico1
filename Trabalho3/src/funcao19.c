```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "funcao19.h"
#include "grafo.h"

typedef struct
{
    int numVertices;
    int numArcos;
    int *inicio;              // Indice do primeiro arco que sai de cada vertice
    int *proxArco;            // Indice do proximo arco na lista de adjacencia
    int *destino;             // Vertice de destino de cada arco
    long long *capOriginal;   // Capacidade original de cada arco, em Mbps
    long long *capResidual;   // Capacidade restante de cada arco durante o calculo do fluxo
} Rede;


static Rede *rede_Criar(const Grafo *g)
{
    Rede *r = malloc(sizeof(Rede));
    if (r == NULL)
        return NULL;

    // Percorre as listas de adjacencia para contar as arestas distintas
    int numArestas = 0;
    for (int u = 0; u < g->numVertices; u++)
    {
        for (Aresta *a = g->vertices[u].inicio; a != NULL; a = a->prox)
        {
            int v = grafo_BuscaVertice(g, a->idPoPsConectado);
            if (v > u)
                numArestas++;
        }
    }

    // Cada aresta gera dois arcos, um em cada sentido
    r->numVertices = g->numVertices;
    r->numArcos = 2 * numArestas;
    r->inicio = malloc(g->numVertices * sizeof(int) + 1);
    r->proxArco = malloc(r->numArcos * sizeof(int) + 1);
    r->destino = malloc(r->numArcos * sizeof(int) + 1);
    r->capOriginal = malloc(r->numArcos * sizeof(long long) + 1);
    r->capResidual = malloc(r->numArcos * sizeof(long long) + 1);

    if (!r->inicio || !r->proxArco || !r->destino || !r->capOriginal || !r->capResidual)
    {
        free(r->inicio);
        free(r->proxArco);
        free(r->destino);
        free(r->capOriginal);
        free(r->capResidual);
        free(r);
        return NULL;
    }

    for (int i = 0; i < r->numVertices; i++)
        r->inicio[i] = -1;

    // Percorre novamente o grafo para construir os pares de arcos
    int arco = 0;
    for (int u = 0; u < g->numVertices; u++)
    {
        for (Aresta *a = g->vertices[u].inicio; a != NULL; a = a->prox)
        {
            int v = grafo_BuscaVertice(g, a->idPoPsConectado);

            // Evita processar novamente uma aresta ja contabilizada.
            if (v <= u)
                continue;

            // Converte a capacidade de Gbps para Mbps,
            long long capMbps = (long long)(a->velocidade * 1024.0 + 0.5);

            // Cria o arco no sentido da origem para o destino
            r->destino[arco] = v;
            r->capOriginal[arco] = capMbps;
            r->proxArco[arco] = r->inicio[u];
            r->inicio[u] = arco;

            // Cria o arco no sentido contrario, associado ao primeiro
            r->destino[arco + 1] = u;
            r->capOriginal[arco + 1] = capMbps;
            r->proxArco[arco + 1] = r->inicio[v];
            r->inicio[v] = arco + 1;

            // Avanca duas posicoes para manter os arcos em pares
            arco += 2;
        }
    }

    return r;
}

// Libera toda a memoria utilizada pela representacao da rede de fluxo.
static void rede_Liberar(Rede *r)
{
    if (r == NULL)
        return;

    free(r->inicio);
    free(r->proxArco);
    free(r->destino);
    free(r->capOriginal);
    free(r->capResidual);
    free(r);
}

// Calcula o fluxo maximo entre os vertices s e t utilizando
// o algoritmo de Edmonds-Karp, uma implementacao do metodo
// de Ford-Fulkerson que utiliza busca em largura (BFS).
// Os vetores pai e fila sao previamente alocados pelo chamador.
static long long rede_FluxoMaximo(Rede *r, int s, int t, int *pai, int *fila)
{
    // Restaura as capacidades originais para iniciar uma nova consult
    memcpy(r->capResidual, r->capOriginal, r->numArcos * sizeof(long long));

    long long total = 0;

    while (1)
    {
        // Inicializa os vertices como nao visitados
        // O vetor pai armazena o arco utilizado para chegar a cada vertice
        for (int i = 0; i < r->numVertices; i++)
            pai[i] = -1;

        // Inicializa a fila da busca em largura e marca a origem como visitada
        int ini = 0, fim = 0;
        fila[fim++] = s;
        pai[s] = -2;

        // Busca um caminho aumentante da origem ate o destino
        // Somente arcos com capacidade residual positiva podem ser utilizados
        while (ini < fim && pai[t] == -1)
        {
            int u = fila[ini++];
            for (int a = r->inicio[u]; a != -1; a = r->proxArco[a])
            {
                int v = r->destino[a];
                if (pai[v] == -1 && r->capResidual[a] > 0)
                {
                    // Registra o arco utilizado para alcancar o vertice
                    pai[v] = a;
                    fila[fim++] = v;
                }
            }
        }

        // Se o destino nao foi alcancado, nao existem mais caminhos aumentantes
        if (pai[t] == -1)
            break;

        // Identifica a menor capacidade residual do caminho encontrado
        long long gargalo = LLONG_MAX;
        for (int v = t; v != s; v = r->destino[pai[v] ^ 1])
        {
            if (r->capResidual[pai[v]] < gargalo)
                gargalo = r->capResidual[pai[v]];
        }

        // Atualiza as capacidades residuais dos arcos do caminho:
        // subtrai o fluxo enviado do arco utilizado e adiciona ao arco reverso.
        for (int v = t; v != s; v = r->destino[pai[v] ^ 1])
        {
            r->capResidual[pai[v]] -= gargalo;
            r->capResidual[pai[v] ^ 1] += gargalo;
        }

        // Soma o fluxo enviado pelo caminho ao fluxo total da rede.
        total += gargalo;
    }

    return total;
}

// Funcionalidade 19: calcula o fluxo maximo entre pares de PoPs

void funcao_FLUXO(char *nomeBin, char *campo1, char *nomeBin2, char *campo2, int n)
{
    // Verifica se os campos utilizados na juncao correspondem a idPoPs
    if (strcmp(campo1, "idPoPs") != 0 || strcmp(campo2, "idPoPs") != 0)
    {
        printf("Falha na execucao da funcionalidade.\n");
        return;
    }

    // Constroi o grafo
    Grafo *g = grafo_Criar(nomeBin, nomeBin2);
    if (g == NULL)
    {
        printf("Falha na execucao da funcionalidade.\n");
        return;
    }

    // Constroi a rede de fluxo e aloca os vetores auxiliares do algoritmo
    Rede *r = rede_Criar(g);
    int *pai = malloc(g->numVertices * sizeof(int) + 1);
    int *fila = malloc(g->numVertices * sizeof(int) + 1);

    // Verifica se todas as estruturas necessarias foram alocadas
    if (r == NULL || pai == NULL || fila == NULL)
    {
        printf("Falha na execucao da funcionalidade.\n");
        rede_Liberar(r);
        free(pai);
        free(fila);
        grafo_Liberar(g);
        return;
    }

    // Processa cada consulta de fluxo maximo
    for (int i = 0; i < n; i++)
    {
        int m, origem, destino;
        scanf("%d %d %d", &m, &origem, &destino);

        // Localiza 
        int s = grafo_BuscaVertice(g, origem);
        int t = grafo_BuscaVertice(g, destino);

        long long fluxo = -1;

        // Verifica se os dois PoPs existem e se sao vertices diferentes
        if (s != -1 && t != -1 && s != t)
        {
            fluxo = rede_FluxoMaximo(r, s, t, pai, fila);

            // Fluxo zero indica que nao existe caminho entre os PoPs
            if (fluxo == 0)
                fluxo = -1;
        }

  
        if (fluxo == -1)
            printf("Fluxo maximo entre %d e %d: -1\n", origem, destino);
        else
            printf("Fluxo maximo entre %d e %d: %lld Mbps\n", origem, destino, fluxo);
    }

    // Libera todas as estruturas utilizadas
    rede_Liberar(r);
    free(pai);
    free(fila);
    grafo_Liberar(g);
}
```