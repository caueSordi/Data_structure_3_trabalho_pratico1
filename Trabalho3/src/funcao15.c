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
typedef struct {
    char nomeCampo[TAM_NOME_CAMPO];
    int numOrd;
} campoOrdenacao;

typedef int (*FuncaoComparacao)(const void *, const void *);

static campoOrdenacao *g_campos;
static int g_nCanpos;

//funcoes de comparação
static int comparaCampoInt(int a, int b)
{
    if( a < b) return -1;
    if(a > b) return 1;

    return 0;
}

static int comparaCampoIntNulo(int a , int b){
    int aNulo =0;
    int bNulo = 0;

    if( a == -1) aNulo = 1;
    if( b == -1) bNulo = 1;

    if (aNulo == 1 && bNulo == 1) return 0;
    if(aNulo == 1) return 1;
    if( bNulo == 1) return -1;

    return comparaCampoInt(a, b);
    
}

static int comparaCampoStringNulo(const char *a , const char *b){
    int aNulo =0;
    int bNulo = 0;

    if( a == NULL || a[0] == '\0') aNulo = 1;
    if( b == NULL || b[0] == '\0') bNulo = 1;

    if (aNulo == 1 && bNulo == 1) return 0;
    if(aNulo == 1) return 1;
    if( bNulo == 1) return -1;

    return strcmp(a,b);
    
}

static int comparaCampoCharNulo( char a ,  char b){
    int aNulo =0;
    int bNulo = 0;

    if( a == '$') aNulo = 1;
    if( b == '$') bNulo = 1;

    if (aNulo == 1 && bNulo == 1) return 0;
    if(aNulo == 1) return 1;
    if( bNulo == 1) return -1;

    return comparaCampoInt((unsigned char) a, (unsigned char)b);
    
}

static int comparaRegistroConexao(const void *pont_a, const void *pont_b){
    const RegistroConexao *regA =  (const RegistroConexao *) pont_a;
    const RegistroConexao *regB =  (const RegistroConexao *) pont_b;

    int resultado;

    for(int i =0; i < g_nCanpos; i++)
    {
        
    }
}
//realiza o swap sem requisito do tipo
static void swap(void *a, void *b, size_t tam){
    unsigned char *pont_a = a;
    unsigned char *pont_b = b, aux;

    while(tam--)
    {
        aux = *pont_a;
        *pont_a++ = *pont_b;
        *pont_b++ = aux;
    }
}

static void particiona(unsigned char *base, int inicio, int final, size_t tam, FuncaoComparacao cmp){
    while(inicio < final){
        //escolha do pivo
        int meio = inicio + (final - inicio) /2;
        swap(base + meio * tam, base + final *tam, tam);

        void *pivo = base + final * tam;;
        int i = inicio;
        for (int j = inicio; j< final; j++)
        {
            if(cmp(base +j *tam, pivo) < 0 ){
                swap(base + i * tam, base + j * tam, tam);
                i++;
            }
        }

        swap(base + i * tam, base  + final*tam, tam);
        //lida com a parte menor
        if( i - inicio < final - i){
            particiona(base, inicio, i -1, tam, cmp);
            inicio = i + 1;
        }
        else{
            particiona(base, i+1, final, tam, cmp);
            final = i -1;
        }

    }
}

void quicksort(void *base, int n, size_t tam, FuncaoComparacao cmp){
    if(base == NULL || n < 2)
    {
        return;
    }
    particiona((unsigned char *)base, 0, n -1, tam, cmp);
}


void funcao_ORDERBY(char *nomeBin1, int tipoarq, char *nomeNovoArq, int n){
    campoOrdenacao campoOrd[n];

    for(int i=0; i< n; i++)
    {
        scanf("%d %s", &campoOrd[i].numOrd, campoOrd[i].nomeCampo);
    }

    //abertura dos arquivos conforme o tipo
    FILE *arqBIN, *arqNovo;
    arquivo_Abertura(arqBIN, nomeBin1, "rb");
    
    //criando o novo arquivo ebinario 
    arquivo_Abertura(&arqNovo, nomeNovoArq, "wb");

    //leitura do arquivo 1 e verificação
    //posicionando conforme o tamanho do cab 1 ou 2
    int qtdReg =0;
    if (tipoarq == 1)
    {
        RegistroConexao *reg;
        CabecalhoConexao *cab;
        Ler_Cabecalho1(arqBIN, &cab);

        qtdReg = cab->nroPares;
    
    }
    else{
        fseek(arqBIN, TAM_CABECALHO2-4, SEEK_SET);
        RegistroPoPs *reg;
        CabecalhoPoPs *cab;
        Ler_Cabecalho(arqBIN, &cab);

        qtdReg = cab->nroPoPs;
        
    }



}   

