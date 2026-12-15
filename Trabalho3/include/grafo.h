#ifndef GRAFO_H
#define GRAFO_H

//estruturas necessárias pra criação do grafo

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