#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registropops.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// case 11 implementada com busca indexada e sequencial
void funcao_READVALUEPoPs(char *nomeBin, char *nomeIndice, int nBuscas)
{
    FILE *arqBIN = fopen(nomeBin, "rb");
    FILE *arqIND = fopen(nomeIndice, "rb");

    if (arqBIN == NULL || arqIND == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        if (arqBIN)
            fclose(arqBIN);
        if (arqIND)
            fclose(arqIND);
        return;
    }

    CabecalhoPoPs cab;
    if (!Ler_CabecalhoPoPs(arqBIN, &cab) || cab.status == STATUS_INCONSISTENTE)
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        fclose(arqIND);
        return;
    }

    char statusIndice;
    if (fread(&statusIndice, sizeof(char), 1, arqIND) != 1 || statusIndice == '0')
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        fclose(arqIND);
        return;
    }

    // carrega indice inteiro para a memoria
    fseek(arqIND, 0, SEEK_END);
    long long tamIndice = ftell(arqIND) - 1; // desconta cabecalho
    int qtdIndices = tamIndice / 12;
    RegistroIndice *indices = NULL;

    if (qtdIndices > 0)
    {
        indices = malloc(qtdIndices * sizeof(RegistroIndice));
        fseek(arqIND, 1, SEEK_SET);
        for (int i = 0; i < qtdIndices; i++)
        {
            fread(&indices[i].idPoPs, sizeof(int), 1, arqIND);
            fread(&indices[i].byteOffset, sizeof(long long), 1, arqIND);
        }
    }
    fclose(arqIND);

    // faz as buscas
    for (int i = 0; i < nBuscas; i++)
    {
        int m;
        scanf("%d", &m);

        Criterio *criterios = malloc(m * sizeof(Criterio));
        int temIdPops = 0;
        int idBuscado = -1;

        for (int j = 0; j < m; j++)
        {
            scanf("%s", criterios[j].nomeCampo);
            ScanQuoteString(criterios[j].valor); // lida com as aspas para tratar strings

            // checa se possui campo indexado para decidir a estrategia
            if (strcmp(criterios[j].nomeCampo, "idPoPs") == 0)
            {
                temIdPops = 1;
                idBuscado = atoi(criterios[j].valor);
            }
        }

        int encontrado = 0;

        if (temIdPops && indices != NULL)
        {
            // executa busca indexada super rapida usando o idPoPs
            long long offset = busca_binaria_indice(indices, qtdIndices, idBuscado);
            if (offset != -1)
            {
                RegistroPoPs reg;
                if (Ler_registro_offsetPoPs(arqBIN, offset, &reg))
                {
                    // testa se atende a TODOS os outros criterios
                    if (Registro_satisfazPoPs(&reg, criterios, m))
                    {
                        Imprimir_registroPoPs(&reg);
                        encontrado = 1;
                    }
                }
            }
        }
        else
        {
            // fallback para a busca sequencial varrendo o arquivo inteiro
            arquivo_PosCabecalho(arqBIN);
            RegistroPoPs reg;
            while (Ler_registroPoPs(arqBIN, &reg))
            {
                if (Registro_satisfazPoPs(&reg, criterios, m))
                {
                    Imprimir_registroPoPs(&reg);
                    encontrado = 1;
                }
            }
        }

        if (!encontrado)
        {
            printf("Registro inexistente.\n");
        }
        printf("\n");
        free(criterios);
    }
    fclose(arqBIN);
    fclose(arqIND);
    if (indices)
        free(indices);
    
    return;
}
