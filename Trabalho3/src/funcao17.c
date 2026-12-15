#include <stdio.h>
#include <string.h>
#include "funcao17.h"
#include "grafo.h"

void funcao_GRAFO(char *nomeBin, char *campo1, char *nomeBin2, char *campo2)
{
    //cverifica se os campos sao validos
    if (campo1 != NULL && campo2 != NULL)
    {
        if (strcmp(campo1, "idPoPs") != 0 || strcmp(campo2, "idPoPs") != 0)
        {
            printf("Falha no processamento do arquivo.\n");
            return;
        }
    }
    //cria o grafo
    Grafo *g = grafo_Criar(nomeBin, nomeBin2);
    if (g == NULL)
        return;

        //imprime e libera a memoria uitlziada
    grafo_Imprimir(g);
    grafo_Liberar(g);
}