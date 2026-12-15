#include <stdlib.h>
#include <string.h>
#include "busca.h"
#include "arquivos.h"
#include "registropops.h"
#include "registroconexao.h"



/* FUNCAO PARA O REGISTRO CONEXAO*/
/* Compara um campo do registro contra o valor textual do critério.
 * Campos inteiros são comparados numericamente (atoi); unidadeMedida
 * é comparado como caractere. Adicione outros "if" aqui se o TP tiver
 * mais campos buscáveis. */
static int conexao_campoBate(const RegistroConexao *reg, const Criterio *c) {
    if (strcmp(c->nomeCampo, "idPoPs") == 0) {
        return reg->IDPoPs == atoi(c->valor);
        
    }
    if (strcmp(c->nomeCampo, "idPoPsConectado") == 0) {
        return reg->IDPoPs_Conectado == atoi(c->valor);
    }
    if (strcmp(c->nomeCampo, "velocidade") == 0) {
        return reg->velocidade == atoi(c->valor);
    }
    if (strcmp(c->nomeCampo, "unidadeMedida") == 0) {
        return reg->unidade_medida == c->valor[0];
    }
    /* nome de campo desconhecido: não bate com nada */
    return 0;
}

int conexao_Registro_satisfaz(const RegistroConexao *reg, const Criterio *criterios, int nCriterios) {
    if (reg->removido == REGISTRO_REMOVIDO) return 0;

    for (int i = 0; i < nCriterios; i++) {
        if (!conexao_campoBate(reg, &criterios[i])) return 0;
    }
    return 1; /* bateu em TODOS os critérios */
}

int conexao_Buscar_sequencial(FILE *arquivo, const Criterio *criterios, int nCriterios,
                      int rrnEncontrados[], int maxResultados) {
    RegistroConexao reg;
    int rrn = 0;
    int total = 0;

    while (Ler_registroConexao(arquivo, &reg)) {
        if (conexao_Registro_satisfaz(&reg, criterios, nCriterios)) {
            if (total < maxResultados) {
                rrnEncontrados[total] = rrn;
            }
            total++;
        }
        rrn++;
    }
    return total;
}


/* FUNCAO PARA O REGISTRO POPS*/
// novo: compara string do registro com o valor do criterio, "NULO" ou numero vazio casa com campo vazio
static int stringBate(const char *campo, const char *valor)
{
    if (valor[0] == '\0' || strcmp(valor, "NULO") == 0)
    {
        return campo[0] == '\0';
    }
    return strcmp(campo, valor) == 0;
}

/* Compara um campo do registro contra o valor textual do critério.
 * Campos inteiros são comparados numericamente (atoi); campos string
 * são comparados com strcmp. Adicione outros "if" aqui se o TP tiver
 * mais campos buscáveis. */
static int campoBate(const RegistroPoPs *reg, const Criterio *c)
{
    if (strcmp(c->nomeCampo, "idPoPs") == 0){
    if(c->valor[0] == '\0' || strcmp(c->valor, "NULO") == 0){
        return reg->idPoPs == VALOR_NULO_INT;
    }
    
        return reg->idPoPs == atoi(c->valor); // alterado: era IDPoPs
    }
    // novo: siglaPais, nulo e "$$"
    if (strcmp(c->nomeCampo, "siglaPais") == 0)
    {
        if (c->valor[0] == '\0' || strcmp(c->valor, "NULO") == 0)
        {
            return reg->siglaPais[0] == VALOR_NULO_CHAR;
        }
        return reg->siglaPais[0] == c->valor[0] && reg->siglaPais[1] == c->valor[1];
    }

    if (strcmp(c->nomeCampo, "nomePoPs") == 0)
    {
        return stringBate(reg->nomePoPs, c->valor);
    }
    if (strcmp(c->nomeCampo, "nomePais") == 0)
    {
        return stringBate(reg->nomePais, c->valor);
    }
    /* nome de campo desconhecido: não bate com nada */
    return 0;
}

int Registro_satisfazPoPs(const RegistroPoPs *reg, const Criterio *criterios, int nCriterios)
{
    if (reg->removido == REGISTRO_REMOVIDO)
        return 0;

    for (int i = 0; i < nCriterios; i++)
    {
        if (!campoBate(reg, &criterios[i]))
            return 0;
    }
    return 1; /* bateu em TODOS os critérios */
}

int Buscar_sequencial(FILE *arquivo, const Criterio *criterios, int nCriterios,
                      long long offsetsEncontrados[], int maxResultados)
{ // alterado: era int rrnEncontrados[] @
    RegistroPoPs reg;
    int total = 0;

    arquivo_PosCabecalho(arquivo); // novo: comeca sempre no primeiro registro
    long long offset = arquivo_PosicaoAtual(arquivo);

    while (Ler_registroPoPs(arquivo, &reg))
    {
        if (Registro_satisfazPoPs(&reg, criterios, nCriterios))
        {
            if (total < maxResultados)
            {
                offsetsEncontrados[total] = offset; // alterado: era rrnEncontrados
            }
            total++;
        }
        offset = arquivo_PosicaoAtual(arquivo);
    }
    return total;
}

// novo: compara indices para o qsort
int compara_indice(const void *a, const void *b)
{
    RegistroIndice *ri1 = (RegistroIndice *)a;
    RegistroIndice *ri2 = (RegistroIndice *)b;
    if (ri1->idPoPs < ri2->idPoPs)
        return -1;
    if (ri1->idPoPs > ri2->idPoPs)
        return 1;
    return 0;
}

// busca binaria no vetor de indices

long long busca_binaria_indice(RegistroIndice *indices, int qtd, int idBuscado)
{
    int esq = 0, dir = qtd - 1;
    while (esq <= dir)
    {
        int meio = esq + (dir - esq) / 2;
        if (indices[meio].idPoPs == idBuscado)
        {
            return indices[meio].byteOffset;
        }
        else if (indices[meio].idPoPs < idBuscado)
        {
            esq = meio + 1;
        }
        else
        {
            dir = meio - 1;
        }
    }
    return -1; // caso de falha
}
/* removido:
os campos idPoPsConectado, velocidade e unidadeMedida do campoBate
a variavel rrn do Buscar_sequencial pq nao usamos mais RRN*/

