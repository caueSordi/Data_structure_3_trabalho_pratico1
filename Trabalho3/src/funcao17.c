#include <stdio.h>
#include <string.h>
#include "funcao17.h"
#include "grafo.h"

void funcao_GRAFO(char *nomeBin, char *campo1, char *nomeBin2, char *campo2)
{
    // Valida nomes dos campos se passados pela linha de comando
    if (campo1 != NULL && campo2 != NULL)
    {
        if (strcmp(campo1, "idPoPs") != 0 || strcmp(campo2, "idPoPs") != 0)
        {
            printf("Falha no processamento do arquivo.\n");
            return;
        }
    }

    Grafo *g = grafo_Criar(nomeBin, nomeBin2);
    if (g == NULL)
        return;

    grafo_Imprimir(g);
    grafo_Liberar(g);
}