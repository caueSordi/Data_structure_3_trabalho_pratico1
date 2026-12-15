#ifndef GRAFO_H
#define GRAFO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "registropops.h"
#include "registroconexao.h"
#include "arquivos.h"
#include "ordenacao.h"

typedef struct Aresta
{
    int idPoPsConectado;
    double velocidade; // Em Gbps
    struct Aresta *prox;
} Aresta;

typedef struct
{
    int idPoPs;
    char *nomePoPs;
    char *nomePais;
    char siglaPais[3];
    Aresta *inicio;
} Vertice;

typedef struct
{
    Vertice *vertices;
    int numVertices;
} Grafo;

Grafo *grafo_Criar(const char *nomeBinPoPs, const char *nomeBinConexao);
void grafo_Imprimir(const Grafo *g);
void grafo_Liberar(Grafo *g);
int grafo_BuscaVertice(const Grafo *g, int idBuscado);

#endif