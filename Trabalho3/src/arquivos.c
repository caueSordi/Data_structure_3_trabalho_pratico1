#include <string.h>
#include <stdlib.h>
#include "arquivos.h"


// o layout do arquivo exige estes tamanhos @
_Static_assert(sizeof(long long) == 8, "long long precisa ter 8 bytes");
_Static_assert(sizeof(int) == 4, "int precisa ter 4 bytes");

#define TAM_LINHA_CSV 1024
#define NUM_COLUNAS_CSV 5

// abertura, fechamento e posicionamento @

int arquivo_Abertura(FILE **arq, const char *nome, const char *modo)
{
    *arq = fopen(nome, modo);
    return *arq != NULL;
}

void arquivo_Close(FILE **arq)
{
    if (*arq != NULL) {
        fclose(*arq);
        *arq = NULL;
    }
}

void arquivo_inicio(FILE *arq)
{
    fseek(arq, 0, SEEK_SET);
}

void arquivo_PosCabecalho(FILE *arq)
{
    fseek(arq, TAM_CABECALHO, SEEK_SET);
}

void arquivo_Posiciona(FILE *arq, long long offset)
{
    fseek(arq, (long)offset, SEEK_SET);
}

void arquivo_PosicionaFinal(FILE *arq){
    fseek(arq, 0, SEEK_END);
}

long long arquivo_PosicaoAtual(FILE *arq)
{
    return (long long)ftell(arq);
}

// escrita @

void arquivo_EscreveChar(FILE *arq, char c)
{
    fwrite(&c, sizeof(char), 1, arq);
}

void arquivo_EscreveInt(FILE *arq, int valor)
{
    fwrite(&valor, sizeof(int), 1, arq);
}

void arquivo_EscreveLongLong(FILE *arq, long long valor)
{
    fwrite(&valor, sizeof(long long), 1, arq);
}

void arquivo_EscreveString(FILE *arq, const char *s)
{
    size_t n = strlen(s);
    if (n > 0)
        fwrite(s, sizeof(char), n, arq);
}

void arquivo_EscreveLixo(FILE *arq, int n)
{
    for (int i = 0; i < n; i++)
        arquivo_EscreveChar(arq, VALOR_NULO_CHAR);
}

// leitura @

int arquivo_LeChar(FILE *arq, char *c)
{
    return fread(c, sizeof(char), 1, arq) == 1;
}

int arquivo_LeInt(FILE *arq, int *valor)
{
    return fread(valor, sizeof(int), 1, arq) == 1;
}

int arquivo_LeLongLong(FILE *arq, long long *valor)
{
    return fread(valor, sizeof(long long), 1, arq) == 1;
}

int arquivo_LeStringAteDelim(FILE *arq, char *dest, int tamMax)
{
    int n = 0;
    int c;
   
    while ((c = fgetc(arq)) != EOF) {
        if (c == DELIMITADOR ) {
            dest[n] = '\0';
            return 1;
        }
        // o que passar do limite e descartado @
        if (n < tamMax - 1)
            dest[n++] = (char)c;
    }

    // acabou o arquivo antes do '|' @
    dest[n] = '\0';
    return 0;
}

// csv @

// copia a string sem estourar o tamanho do destino @
static void copia_string(char *destino, const char *origem, int tamMax)
{
    strncpy(destino, origem, tamMax - 1);
    destino[tamMax - 1] = '\0';
}

int csv_LeLinha(FILE *arqCSV, RegistroPoPs *reg)
{
    char linha[TAM_LINHA_CSV];
    
    // pula linhas em branco @
    do {
        if (fgets(linha, sizeof(linha), arqCSV) == NULL)
            return 0;
        linha[strcspn(linha, "\r\n")] = '\0';
    } while (linha[0] == '\0');

    Inicializa_registroPoPs(reg);

    // separa as colunas sem usar strtok, para nao perder as vazias @
    char *campos[NUM_COLUNAS_CSV];
    int n = 0;
    int emAspas = 0;
    char *p = linha;

    campos[n++] = p;
    while (*p != '\0' && n < NUM_COLUNAS_CSV) {
        if(*p == '"'){
            emAspas = !emAspas;
        }
        else if (*p == ',' && !emAspas) {
            *p = '\0';
            campos[n++] = p + 1;
        }
        p++;
    }

    // colunas que faltaram apontam para o fim da linha, ou seja, vazias @
    for (int i = n; i < NUM_COLUNAS_CSV; i++)
        campos[i] = p;
    
    // ordem das colunas: idPoPs, nomePoPs, nomePais, siglaPais @
    reg->idPoPs = (campos[1][0] == '\0') ? VALOR_NULO_INT : atoi(campos[1]);
    copia_string(reg->nomePoPs, campos[2], TAM_MAX_STRING);
    copia_string(reg->nomePais, campos[3], TAM_MAX_STRING);

    // sigla vazia continua "$$" (nulo) @
    if (campos[4][0] != '\0') {
        reg->siglaPais[0] = campos[4][0];
        reg->siglaPais[1] = (campos[4][1] != '\0') ? campos[4][1] : VALOR_NULO_CHAR;
    }

    return 1;
}

//leitura do arquivo csv blindada contra espaços vazios (trim)
int csv_LeLinhaConexao(FILE *arqCSV, int *idPoPs, int *idPoPsConectado, int *velocidade, char *unidadeMedida){
    char linha[500];
    if(fgets(linha, sizeof(linha), arqCSV) == NULL){
        return 0; // EOF
    }

    // Remove a quebra de linha do final
    linha[strcspn(linha, "\r\n")] = '\0';

    char buffer[50];
    int pos = 0, col = 0;
    char *ptr = linha;

    *idPoPs = -1;
    *idPoPsConectado = -1;
    *velocidade = -1;
    *unidadeMedida = '$';

    while (*ptr != '\0' && col < 4) {
        pos = 0;
        // Ignora espaços em branco antes do valor
        while (*ptr == ' ' || *ptr == '\t') ptr++;
        
        // Lê os caracteres até achar a vírgula
        while (*ptr != ',' && *ptr != '\0') {
            buffer[pos++] = *ptr++;
        }
        
        // Ignora espaços em branco no final do valor (trim)
        while (pos > 0 && (buffer[pos-1] == ' ' || buffer[pos-1] == '\t')) pos--;
        buffer[pos] = '\0';

        if (pos > 0) {
            if (col == 0) *idPoPs = atoi(buffer);
            else if (col == 1) *idPoPsConectado = atoi(buffer);
            else if (col == 2) *velocidade = atoi(buffer);
            else if (col == 3) *unidadeMedida = buffer[0];
        }

        if (*ptr == ',') ptr++; 
        col++;
    }
    return 1;
}

