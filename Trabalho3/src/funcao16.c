#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registroconexao.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"

void funcao_JOIN(char *nomeBin, char *campo1, char *nomeBin2, char *campo2)
{
    FILE *arquivo1, *arquivo2;

    // Abertura dos arquivos 1 e 2
    arquivo_Abertura(&arquivo1, nomeBin, "rb");
    if (arquivo1 == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return;
    }
    CabecalhoPoPs cab1;
    Ler_CabecalhoPoPs(arquivo1, &cab1);
    if (cab1.status == '0')
    {
        fclose(arquivo1);
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    arquivo_Abertura(&arquivo2, nomeBin2, "rb");
    if (arquivo2 == NULL)
    {
        fclose(arquivo1);
        printf("Falha no processamento do arquivo.\n");
        return;
    }
    CabecalhoConexao cab2;
    Ler_CabecalhoConexao(arquivo2, &cab2);
    if (cab2.status == '0')
    {
        fclose(arquivo1);
        fclose(arquivo2);
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    // Carregando os registro conforme seus tipos
    int cap1 = 16, qtd1 = 0;
    RegistroPoPs *reg1 = malloc(cap1 * sizeof(RegistroPoPs));
    long long offset = 25; // tamanho do cabecalho do PoPs

    // carregando os registro na RAM
    // Arquivo 1
    while (offset < cab1.proxByteOffset)
    {
        RegistroPoPs aux = {0};
        Ler_registroPoPs(arquivo1, &aux);
        offset += aux.tamanhoRegistro;

        if (aux.removido == REGISTRO_REMOVIDO)
            continue;

        // duplica a capacidade
        if (qtd1 == cap1)
        {
            cap1 *= 2;
            reg1 = realloc(reg1, cap1 * sizeof(RegistroPoPs));
        }
        reg1[qtd1++] = aux;
    }

    // leitura do registro tipo Conexao
    int total2 = cab2.proxRNN;
    int qtd2 = 0;
    RegistroConexao *reg2 = malloc(total2 * sizeof(RegistroConexao));

    // carregando os registro na RAM
    for (int i = 0; i < total2; i++)
    {
        RegistroConexao aux2;
        Ler_registroConexao(arquivo2, &aux2);
        if (aux2.removido == REGISTRO_REMOVIDO)
        {
            continue;
        }
        // os reg validos serao armazenados
        reg2[qtd2++] = aux2;
    }

    // fechamento dos arquivos
    fclose(arquivo1);
    fclose(arquivo2);

    // verificação dos campos
    if (strcmp(campo1, "idPoPs") != 0 || strcmp(campo2, "idPoPs") != 0)
    {
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    int i = 0, j = 0;
    int flagFind = 0;

    // comparacao entre os arquivos
    while (i < qtd1 && j < qtd2)
    {
        // campos diferentes avança a posicao
        if (reg1[i].idPoPs < reg2[j].IDPoPs)
            i++;

        else if (reg1[i].idPoPs > reg2[j].IDPoPs)
            j++;

        else // campos iguais
        {
            flagFind = 1;
            printf("%d ", reg1[i].idPoPs);
            if (reg1[i].nomePoPs != NULL && reg1[i].nomePoPs[0] != '\0')
            {
                printf("%s ", reg1[i].nomePoPs);
            }
            else
            {
                printf("NULO ");
            }
            if (reg1[i].nomePais != NULL && reg1[i].nomePais[0] != '\0')
            {
                printf("%s ", reg1[i].nomePais);
            }
            else
            {
                printf("NULO ");
            }
            if (reg1[i].siglaPais[0] != '$')
            {
                printf("%.2s", reg1[i].siglaPais);
            }
            else
            {
                printf("NULO");
            }
            //verifica a segunda metade e imprime os campos 
            while (j < qtd2 && reg2[j].IDPoPs == reg1[i].idPoPs)
            {
                printf(" %d", reg2[j].IDPoPs_Conectado);

                if (reg2[j].velocidade != -1)
                    printf(" %d", reg2[j].velocidade);
                else
                    printf(" NULO");

                if (reg2[j].unidade_medida != '$')
                    printf(" %c", reg2[j].unidade_medida);
                else
                    printf(" NULO");

                j++;
            }
            printf("\n");
            i++;
        }
    }

    if (!flagFind) // se nao encontrado, impressao do aviso
    {
        printf("Registro inexistente.\n");
    }

    // Libera memória
    free(reg1);
    free(reg2);
}