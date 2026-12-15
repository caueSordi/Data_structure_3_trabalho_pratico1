#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registropops.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"

#define TAM_CABECALHO1 17
#define TAM_CABECALHO2 25
typedef struct
{
    char nomeCampo[TAM_NOME_CAMPO];
    int numOrd;
} campoOrdenacao;

typedef int (*FuncaoComparacao)(const void *, const void *);

static campoOrdenacao *g_campos;
static int g_nCampos;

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

static int comparaRegistroConexao(const void *pont_a, const void *pont_b)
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
static int comparaRegistroPoPs(const void *pont_a, const void *pont_b)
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

void funcao_ORDERBY(char *nomeBin1, int tipoarq, char *nomeNovoArq, int n)
{
    campoOrdenacao campoOrd[n];
    // leitura dos campos

    for (int i = 0; i < n; i++)
    {
        scanf("%d %s", &campoOrd[i].numOrd, campoOrd[i].nomeCampo);
    }

    // ordenando os criterios
    for (int i = 1; i < n; i++)
    {
        campoOrdenacao chave = campoOrd[i];
        int j = i - 1;

        while (j >= 0 && campoOrd[j].numOrd > chave.numOrd)
        {
            campoOrd[j + 1] = campoOrd[j];
            j--;
        }
        campoOrd[j + 1] = chave;
    }

    g_campos = campoOrd;
    g_nCampos = n;

    // abertura dos arquivos conforme o tipo
    FILE *arqBIN, *arqNovo;
    arquivo_Abertura(&arqBIN, nomeBin1, "rb");
    if (arqBIN == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    if (tipoarq == 1)
    {
        CabecalhoConexao cab1;
        Ler_CabecalhoConexao(arqBIN, &cab1);
        if (cab1.status == '0')
        {
            fclose(arqBIN);
            printf("Falha no processamento do arquivo.\n");
            return;
        }
        // criando o novo arquivo ebinario
        arquivo_Abertura(&arqNovo, nomeNovoArq, "wb");
        if (arqNovo == NULL)
        {
            printf("Falha no processamento do arquivo.\n");
            fclose(arqBIN);
            return;
        }
        int total = cab1.proxRNN;
        int qtd = 0;
        RegistroConexao *reg1 = malloc(total * sizeof(RegistroConexao));

        // carregando os registro na RAM
        for (int i = 0; i < total; i++)
        {
            RegistroConexao aux;

            Ler_registroConexao(arqBIN, &aux);
            if (aux.removido == REGISTRO_REMOVIDO)
            {
                continue;
            }
            // os reg validos serao armazenados
            reg1[qtd] = aux;
            qtd++;
        }
        // ordenando o registro
        quicksort(reg1, qtd, sizeof(RegistroConexao), comparaRegistroConexao);

        // montando o novo cabecalho
        CabecalhoConexao novo;
        novo.status = '0';
        novo.topoPilha = -1;
        novo.proxRNN = qtd;
        novo.nroRegRem = 0;
        novo.nroPares = cab1.nroPares;

        // escrita no novo arquivo
        Escrever_CabecalhoConexao(arqNovo, &novo);
        for (int i = 0; i < qtd; i++)
        {
            reg1[i].removido = '0';
            reg1[i].encadeamento_pilha = -1;
            Escrever_registroConexao(arqNovo, &reg1[i]);
        }

        novo.status = '1';
        fseek(arqNovo, 0, SEEK_SET);
        Escrever_CabecalhoConexao(arqNovo, &novo);

        free(reg1);
    }
    else
    {
        CabecalhoPoPs cab2;
        Ler_CabecalhoPoPs(arqBIN, &cab2);
        if (cab2.status == '0')
        {
            fclose(arqBIN);

            printf("Falha no processamento do arquivo.\n");
            return;
        }
        // criando o novo arquivo ebinario
        arquivo_Abertura(&arqNovo, nomeNovoArq, "wb");
        if (arqNovo == NULL)
        {
            printf("Falha no processamento do arquivo.\n");
            fclose(arqBIN);
            return;
        }
        int capacidade = 16;
        int qtd = 0;
        RegistroPoPs *reg2 = malloc(capacidade * sizeof(RegistroPoPs));

        long long offset = TAM_CABECALHO2;
        // carregando os registro na RAM
        while (offset < cab2.proxByteOffset)
        {
            RegistroPoPs aux;
            Ler_registroPoPs(arqBIN, &aux);

            offset += tamanho_total_registroPoPs(&aux);

            if (aux.removido == REGISTRO_REMOVIDO)
            {
                
                continue;
            }

            if (qtd == capacidade)
            {
                capacidade *= 2;
                reg2 = realloc(reg2, capacidade * sizeof(RegistroPoPs));
            }
            reg2[qtd++] = aux;
        }

        // ordenando o registro
        quicksort(reg2, qtd, sizeof(RegistroPoPs), comparaRegistroPoPs);

        // montando o novo cabecalho
        CabecalhoPoPs novo;
        novo.status = '0';
        novo.topoLista = -1;
        novo.nroRegRem = 0;
        novo.nroPoPs = qtd;
        novo.proxByteOffset = TAM_CABECALHO2;

        // escrita no novo arquivo
        Escrever_CabecalhoPoPs(arqNovo, &novo);

        for (int i = 0; i < qtd; i++)
        {
            reg2[i].removido = '0';
            reg2[i].encadeamento = -1;
            reg2[i].tamanhoRegistro = calcula_tamanho_registroPoPs(&reg2[i]);

            Escrever_registroPoPs(arqNovo, &reg2[i]);
            novo.proxByteOffset += tamanho_total_registroPoPs(&reg2[i]);
        }

        novo.status = '1';
        fseek(arqNovo, 0, SEEK_SET);
        Escrever_CabecalhoPoPs(arqNovo, &novo);

        
        free(reg2);
    }

    fclose(arqBIN);
    fclose(arqNovo);

    BinarioNaTela(nomeNovoArq);
    return;
}
