#ifndef ORDENACAO_H
#define ORDENACAO_H

#define TAM_CABECALHO1 17
#define TAM_CABECALHO2 25

//funcoes que podem ser utilizadas para ordenação dos registros de dados
//as funcoes foram construidas pra serem genéricas, logo que temos 2 tipos de registros de dados

typedef struct
{
    char nomeCampo[TAM_NOME_CAMPO];
    int numOrd;
} campoOrdenacao;

typedef int (*FuncaoComparacao)(const void *, const void *);

static int comparaCampoInt(int a, int b);
static int comparaCampoIntNulo(int a, int b);
static int comparaCampoStringNulo(const char *a, const char *b);
static int comparaCampoCharNulo(char a, char b);
static int comparaCampoSiglaNulo(const char *a, const char *b);
int comparaRegistroConexao(const void *pont_a, const void *pont_b);
int comparaRegistroPoPs(const void *pont_a, const void *pont_b);
static void swap(void *a, void *b, size_t tam);
static void particiona(unsigned char *base, int inicio, int final, size_t tam, FuncaoComparacao cmp);
void quicksort(void *base, int n, size_t tam, FuncaoComparacao cmp);
void ordenacao_DefineCampos(campoOrdenacao *campos, int n);

#endif