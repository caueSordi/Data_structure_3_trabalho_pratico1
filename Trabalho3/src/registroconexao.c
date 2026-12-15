#include <string.h>
#include <stdlib.h>
#include "registroconexao.h"
#include "arquivos.h"

void Inicializa_registroConexao(RegistroConexao *reg)
{
    reg->removido = REGISTRO_NAO_REMOVIDO;
    reg->encadeamento_pilha = -1;
    reg->IDPoPs = VALOR_NULO_INT;
    reg->velocidade = VALOR_NULO_INT;
    reg->unidade_medida = VALOR_NULO_CHAR;


}

int Ler_registroConexao(FILE *arquivo, RegistroConexao *reg) 
{
    if (fread(&reg->removido,          sizeof(char), 1, arquivo) != 1) return 0;
    if (fread(&reg->encadeamento_pilha, sizeof(int),  1, arquivo) != 1) return 0;
    if (fread(&reg->IDPoPs,            sizeof(int),  1, arquivo) != 1) return 0;
    if (fread(&reg->IDPoPs_Conectado,   sizeof(int),  1, arquivo) != 1) return 0;
    if (fread(&reg->velocidade,        sizeof(int),  1, arquivo) != 1) return 0;
    if (fread(&reg->unidade_medida,     sizeof(char), 1, arquivo) != 1) return 0;
    return 1;
}

long RRN_posicao(int rrn)
{
    return (TAMANHO_CABECALHOCONEXAO + (long)rrn * TAMANHO_REGISTRO);

}

int Ler_registro_rrnConexao(FILE *arquivo, int rrn, RegistroConexao *reg)
{
    if (fseek(arquivo, RRN_posicao(rrn), SEEK_SET) != 0)
        return 0;
    return Ler_registroConexao(arquivo, reg);
}


void Escrever_registroConexao(FILE *arquivo,  RegistroConexao *reg) 
{
    fwrite(&reg->removido,          sizeof(char), 1, arquivo);
    fwrite(&reg->encadeamento_pilha, sizeof(int),  1, arquivo);
    fwrite(&reg->IDPoPs,            sizeof(int),  1, arquivo);
    fwrite(&reg->IDPoPs_Conectado,   sizeof(int),  1, arquivo);
    fwrite(&reg->velocidade,        sizeof(int),  1, arquivo);
    fwrite(&reg->unidade_medida,     sizeof(char), 1, arquivo);
}
 
void Imprimir_registroConexao(const RegistroConexao *reg)
{
    if (reg->removido == REGISTRO_REMOVIDO)
        return; /* nunca imprime removidos */

    if (reg->IDPoPs == VALOR_NULO_INT)
        printf("NULO ");
    else
        printf("%d ", reg->IDPoPs);

    if (reg->IDPoPs_Conectado == VALOR_NULO_INT)
        printf("NULO ");
    else
        printf("%d ", reg->IDPoPs_Conectado);

    if (reg->velocidade == VALOR_NULO_INT)
        printf("NULO ");
    else
        printf("%d ", reg->velocidade);

    if (reg->unidade_medida == VALOR_NULO_CHAR)
        printf("NULO\n");
    else
        printf("\"%c\"\n", reg->unidade_medida);
}

int registro_SatisfazCriterioConexao(RegistroConexao *reg, char nomeCampo[][20], char valorCampo[][20], int quantCampos){
    for(int i=0; i< quantCampos; i++)
    {
        if(!strcmp(nomeCampo[i], "idPoPs")){
            int valor = campoIntCMPConexao(valorCampo[i]);
            if(reg->IDPoPs != valor)
                return 0;
        }
        else if(!strcmp(nomeCampo[i], "idPoPsConectado")){
            int valor = campoIntCMPConexao(valorCampo[i]);
            if ((reg->IDPoPs_Conectado != valor))
            {
                return 0;
            }
            
        }
         else if(!strcmp(nomeCampo[i], "velocidade")){
            int valor = campoIntCMPConexao(valorCampo[i]);
            if ((reg->velocidade != valor))
            {
                return 0;
            }
            
        }
         else if(!strcmp(nomeCampo[i], "unidadeMedida")){
            int valor = campoCharCMPConexao(valorCampo[i]);
            if ((reg->unidade_medida != valor))
            {
                return 0;
            }
            
        }
    }

    return 1;//passou por todos e nao achou
}

int campoIntCMPConexao(char *valorTexto){
    if(!strcmp(valorTexto, "NULO")){
        return -1;
    }
    int aux = atoi(valorTexto);
    return aux;
}

char campoCharCMPConexao(char *valorTexto){
    if(!strcmp(valorTexto, "NULO")){
        return '$';
    }
    return valorTexto[0]; // já sem aspas, se você tratou isso no ScanQuoteString
}

int Ler_CabecalhoConexao(FILE *arq, CabecalhoConexao *cab)
{
    arquivo_inicio(arq);
    fread(&cab->status, sizeof(char), 1, arq);
    fread(&cab->topoPilha, sizeof(int), 1, arq);
    fread(&cab->proxRNN, sizeof(int), 1, arq);
    fread(&cab->nroRegRem, sizeof(int), 1, arq);
    fread(&cab->nroPares, sizeof(int), 1, arq);
}


void Escrever_CabecalhoConexao(FILE *arquivo, const CabecalhoConexao *cab)
{
    if (arquivo == NULL || cab == NULL)
    {
        return;
    }

    fseek(arquivo, 0, SEEK_SET);

    fwrite(&cab->status,    sizeof(char), 1, arquivo);
    fwrite(&cab->topoPilha, sizeof(int),  1, arquivo);
    fwrite(&cab->proxRNN,   sizeof(int),  1, arquivo);
    fwrite(&cab->nroRegRem, sizeof(int),  1, arquivo);
    fwrite(&cab->nroPares,  sizeof(int),  1, arquivo);
}

