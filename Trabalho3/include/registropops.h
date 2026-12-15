#ifndef REGISTROPOPS_H
#define REGISTROPOPS_H
#include <stdio.h>


#define STATUS_INCONSISTENTE '0'
#define STATUS_CONSISTENTE '1'

#define REGISTRO_NAO_REMOVIDO '0'
#define REGISTRO_REMOVIDO '1'

#define VALOR_NULO_INT -1
#define VALOR_NULO_CHAR '$'

#define LISTA_VAZIA -1LL
#define DELIMITADOR '|'

#define TAM_CABECALHO 25
#define BYTES_ANTES_TAMANHO 5 // tamanho do registro removido + tamanhoRegistro
#define BYTES_FIXOS_REGISTRO 19// encadeamento(8) + idPoPs(4) + siglaPais(2)
// atencao: assume que tamanhoRegistro nao conta os 5 primeiros bytes

#define TAM_SIGLA 2
#define TAM_MAX_STRING 256
#define TAM_NOME_CAMPO 20


//definindo a struct cabecalh
// 25 bytes: status(1), topoLista(8), proxByteOffset(8), nroRegRem(4), nroPoPs(4) 
typedef struct  {
    char status; 
    long long topoLista; // byte offset do primeiro removido, -1 se nao ha 
    long long proxByteOffset;
    int nroRegRem;
    int nroPoPs;
} CabecalhoPoPs;


typedef struct registroPoPs {
    char removido;
    int tamanhoRegistro;
    long long encadeamento; // byte offset do proximo removido da lista
    int idPoPs;
    char siglaPais[TAM_SIGLA + 1]; // 2 chars + '\0' em memoria, nulo = "$$" 
    char nomePoPs[TAM_MAX_STRING]; // vazio = nulo 
    char nomePais[TAM_MAX_STRING]; // vazio = nulo
} RegistroPoPs; 



void Inicializa_registroPoPs(RegistroPoPs *reg);
//coloca o registro em um estado vazio conhecido antes de inserir dados


int Ler_registroPoPs(FILE *arquivo, RegistroPoPs *reg); 

// le registro ativo ou removido e deixa o ponteiro no proximo registro

int Ler_registro_offsetPoPs(FILE *arquivo, long long offset, RegistroPoPs *reg);

//le um registro do arquivo, por campo e retorna 1 se leu ou 0 se deu erro

// completa com '$' ate tamanhoRegistro, retorna 0 se os dados nao couberem
int Escrever_registroPoPs(FILE *arquivo, const RegistroPoPs *reg);
//escreve um registro no arquivo com todos os campos em ordem

void Imprimir_registroPoPs(const RegistroPoPs *reg);

// valorCampo precisa ter TAM_MAX_STRING colunas, por causa dos campos string
int registro_SatisfazCriterioPoPs(const RegistroPoPs *reg, char nomeCampo[][TAM_NOME_CAMPO], char valorCampo[][TAM_MAX_STRING], int quantCampos);

int campoIntCMPPoPs(const char *valorTexto);

void Inicializa_cabecalhoPoPs(CabecalhoPoPs *cab);
int Ler_CabecalhoPoPs(FILE *arquivo, CabecalhoPoPs *cab);
void Escrever_CabecalhoPoPs(FILE *arquivo, const CabecalhoPoPs *cab);

int calcula_tamanho_registroPoPs(const RegistroPoPs *reg);
int tamanho_total_registroPoPs(const RegistroPoPs *reg);


#endif