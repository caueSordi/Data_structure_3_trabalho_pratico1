#ifndef REGISTROCONEXAO_H
#define REGISTROCONEXAO_H
 
#include <stdio.h>

#define TAMANHO_REMOVIDO    1
#define TAMANHO_ENCADEAMENTO 4
#define TAMANHO_ID_POPS     4
#define TAMANHO_ID_POPS_CONECTADO   4
#define TAMANHO_VELOCIDADE 4
#define TAMANHO_UNIDADE_MEDIDA 1
#define TAMANHO_CABECALHOCONEXAO 17
#define TAMANHO_REGISTRO (TAMANHO_REMOVIDO + TAMANHO_ENCADEAMENTO + TAMANHO_ID_POPS + TAMANHO_ID_POPS_CONECTADO + TAMANHO_VELOCIDADE + TAMANHO_UNIDADE_MEDIDA)

#define REGISTRO_NAO_REMOVIDO '0'
#define REGISTRO_REMOVIDO '1'

#define VALOR_NULO_INT -1

#define VALOR_NULO_CHAR '$'


//definindo a struct cabecalho
//POssui 17 bytes, status(1), topo(4), prox(4), nroRem(4), nroPares(4)
typedef struct {
    char status;
    int topoPilha;
    int proxRNN;
    int nroRegRem;
    int nroPares;
} CabecalhoConexao;

//struct do registro

typedef struct registroConexao
{
    char removido;
    char unidade_medida;
    int velocidade;
    int encadeamento_pilha;
    int IDPoPs;
    int IDPoPs_Conectado;

} RegistroConexao ; 

void inicializar_registroConexao(RegistroConexao *reg);
 //coloca o registro em um estado vazio conhecido antes de inserir dados

int Ler_registroConexao(FILE *arquivo, RegistroConexao *reg); 

int Ler_registro_rrnConexao(FILE *arquivo, int rrn, RegistroConexao *reg);

//le um registro do arquivo, por campo e retorna 1 se leu ou 0 se deu erro ou EOF

void Escrever_registroConexao(FILE *arquivo, RegistroConexao *reg);
//escreve um registro no arquivo com todos os campos em ordem

void Imprimir_registroConexao(const RegistroConexao *reg);

int registro_SatisfazCriterioConexao(RegistroConexao *reg, char nomeCampo[][20], char valorCampo[][20], int quantCampos);

int campoIntCMPConexao(char *valorTexto);

char campoCharCMPConexao(char *valorTexto);

int Ler_CabecalhoConexao(FILE *arquivo, CabecalhoConexao *cab);

void Escrever_CabecalhoConexao(FILE *arquivo, const CabecalhoConexao *cab);

#endif
