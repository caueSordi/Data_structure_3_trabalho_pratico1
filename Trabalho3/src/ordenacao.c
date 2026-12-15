#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registropops.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"
#include "ordenacao.h"

static campoOrdenacao *g_campos;
static int g_nCampos;

void ordenacao_DefineCampos(campoOrdenacao *campos, int n)
{
    g_campos = campos;
    g_nCampos = n;
}
// funcoes de comparação
static int comparaCampoInt(int a, int b)
{
    if (a < b)
        return -1;
    if (a > b)
        return 1;

    return 0;
}

static int comparaCampoIntNulo(int a, int b)
{
    int aNulo = 0;
    int bNulo = 0;

    if (a == -1)
        aNulo = 1;
    if (b == -1)
        bNulo = 1;

    if (aNulo == 1 && bNulo == 1)
        return 0;
    if (aNulo == 1)
        return 1;
    if (bNulo == 1)
        return -1;

    return comparaCampoInt(a, b);
}

static int comparaCampoStringNulo(const char *a, const char *b)
{
    int aNulo = 0;
    int bNulo = 0;

    if (a == NULL || a[0] == '\0')
        aNulo = 1;
    if (b == NULL || b[0] == '\0')
        bNulo = 1;

    if (aNulo == 1 && bNulo == 1)
        return 0;
    if (aNulo == 1)
        return 1;
    if (bNulo == 1)
        return -1;

    return strcmp(a, b);
}

static int comparaCampoCharNulo(char a, char b)
{
    int aNulo = 0;
    int bNulo = 0;

    if (a == '$')
        aNulo = 1;
    if (b == '$')
        bNulo = 1;

    if (aNulo == 1 && bNulo == 1)
        return 0;
    if (aNulo == 1)
        return 1;
    if (bNulo == 1)
        return -1;

    return comparaCampoInt((unsigned char)a, (unsigned char)b);
}

 int comparaRegistroConexao(const void *pont_a, const void *pont_b)
{
    const RegistroConexao *regA = (const RegistroConexao *)pont_a;
    const RegistroConexao *regB = (const RegistroConexao *)pont_b;

    int resultado;

    for (int i = 0; i < g_nCampos; i++)
    {
        resultado = 0;

        if (strcmp(g_campos[i].nomeCampo, "idPoPs") == 0)
        {
            resultado = comparaCampoInt(regA->IDPoPs, regB->IDPoPs);
        }
        else if (strcmp(g_campos[i].nomeCampo, "idPoPsConectado") == 0)
        {
            resultado = comparaCampoInt(regA->IDPoPs_Conectado, regB->IDPoPs_Conectado);
        }
        else if (strcmp(g_campos[i].nomeCampo, "velocidade") == 0)
        {
            resultado = comparaCampoIntNulo(regA->velocidade, regB->velocidade);
        }
        else if (strcmp(g_campos[i].nomeCampo, "unidadeMedida") == 0)
        {
            resultado = comparaCampoCharNulo(regA->unidade_medida, regB->unidade_medida);
        }

        // se resultado for diff de 0, ja temos um veredito
        if (resultado != 0)
        {
            return resultado;
        }
    }

    // caso nao, houve empate
    return 0;
}

static int comparaCampoSiglaNulo(const char *a, const char *b)
{
    int aNulo = 0;
    int bNulo = 0;

    if (a[0] == '$')
        aNulo = 1;
    if (b[0] == '$')
        bNulo = 1;

    if (aNulo == 1 && bNulo == 1)
        return 0;
    if (aNulo == 1)
        return 1;
    if (bNulo == 1)
        return -1;

    return strncmp(a, b, 2);
}
 int comparaRegistroPoPs(const void *pont_a, const void *pont_b)
{
    const RegistroPoPs *regA = (const RegistroPoPs *)pont_a;
    const RegistroPoPs *regB = (const RegistroPoPs *)pont_b;

    int resultado;

    for (int i = 0; i < g_nCampos; i++)
    {
        resultado = 0;

        if (strcmp(g_campos[i].nomeCampo, "idPoPs") == 0)
        {
            resultado = comparaCampoInt(regA->idPoPs, regB->idPoPs);
        }
        else if (strcmp(g_campos[i].nomeCampo, "siglaPais") == 0)
        {
            resultado = comparaCampoSiglaNulo(regA->siglaPais, regB->siglaPais);
        }
        else if (strcmp(g_campos[i].nomeCampo, "nomePoPs") == 0)
        {
            resultado = comparaCampoStringNulo(regA->nomePoPs, regB->nomePoPs);
        }
        else if (strcmp(g_campos[i].nomeCampo, "nomePais") == 0)
        {
            resultado = comparaCampoStringNulo(regA->nomePais, regB->nomePais);
        }

        // se resultado for diff de 0, ja temos um veredito
        if (resultado != 0)
        {
            return resultado;
        }
    }

    // caso nao, houve empate
    return 0;
}
// realiza o swap sem requisito do tipo
static void swap(void *a, void *b, size_t tam)
{
    unsigned char *pont_a = a;
    unsigned char *pont_b = b, aux;

    while (tam--)
    {
        aux = *pont_a;
        *pont_a++ = *pont_b;
        *pont_b++ = aux;
    }
}

static void particiona(unsigned char *base, int inicio, int final, size_t tam, FuncaoComparacao cmp)
{
    while (inicio < final)
    {
        // escolha do pivo
        int meio = inicio + (final - inicio) / 2;
        swap(base + meio * tam, base + final * tam, tam);

        void *pivo = base + final * tam;
        ;
        int i = inicio;
        for (int j = inicio; j < final; j++)
        {
            if (cmp(base + j * tam, pivo) < 0)
            {
                swap(base + i * tam, base + j * tam, tam);
                i++;
            }
        }

        swap(base + i * tam, base + final * tam, tam);
        // lida com a parte menor
        if (i - inicio < final - i)
        {
            particiona(base, inicio, i - 1, tam, cmp);
            inicio = i + 1;
        }
        else
        {
            particiona(base, i + 1, final, tam, cmp);
            final = i - 1;
        }
    }
}

void quicksort(void *base, int n, size_t tam, FuncaoComparacao cmp)
{
    if (base == NULL || n < 2)
    {
        return;
    }
    particiona((unsigned char *)base, 0, n - 1, tam, cmp);
}