#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registropops.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// Aplica em *reg os campos de atualizacao recebidos (pares nomeCampo/valor).
// So os campos citados em "dados" sao alterados; os demais ficam como estavam.
// Valor vazio em siglaPais vira nulo ("$$").
void atualiza_registro(Criterio *dados, int nDados, RegistroPoPs *reg)
{

    for (int i = 0; i < nDados; i++)
    {
        if (strcmp(dados[i].nomeCampo, "idPoPs") == 0)
        {
            reg->idPoPs = campoIntCMPPoPs(dados[i].valor);
        }
        if (strcmp(dados[i].nomeCampo, "nomePoPs") == 0)
        {
            strcpy(reg->nomePoPs, dados[i].valor);
        }
        if (strcmp(dados[i].nomeCampo, "nomePais") == 0)
        {
            strcpy(reg->nomePais, dados[i].valor);
        }
        else if (strcmp(dados[i].nomeCampo, "siglaPais") == 0)
        {
            if (dados[i].valor[0] == '\0')
            {
                reg->siglaPais[0] = VALOR_NULO_CHAR;
                reg->siglaPais[1] = VALOR_NULO_CHAR;
            }
            else
            {
                reg->siglaPais[0] = dados[i].valor[0];
                reg->siglaPais[1] = (dados[i].valor[1] != '\0') ? dados[i].valor[1] : VALOR_NULO_CHAR;
            }
        }
    }
}

// Funcao 14: atualiza registros. Para cada uma das N operacoes le os criterios
// de busca e os campos a atualizar, e para cada registro encontrado:
//  - se o registro atualizado cabe no espaco antigo: sobrescreve no mesmo lugar
//    (o indice so muda se o idPoPs mudou)
//  - se nao cabe: remove logicamente o antigo e insere o novo com Worst Fit
void funcao_UPDATEPoPs(char *nomeBin, char *nomeIdx, int n)
{
    FILE *arqBIN = fopen(nomeBin, "rb+");
    FILE *arqIdx = fopen(nomeIdx, "rb+");

    if (arqBIN == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    if (arqIdx == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        return;
    }

    CabecalhoPoPs cab;
    char statusIdx;
    if (!Ler_CabecalhoPoPs(arqBIN, &cab) || cab.status == STATUS_INCONSISTENTE || !arquivo_LeChar(arqIdx, &statusIdx) || statusIdx == STATUS_INCONSISTENTE)
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        fclose(arqIdx);
        return;
    }

    // carregando o arquido de indice
    fseek(arqIdx, 0, SEEK_END);
    long long tamArqIdx = arquivo_PosicaoAtual(arqIdx);
    int qtdIdx = (int)((tamArqIdx - 1) / (sizeof(int) + sizeof(long long)));
    RegistroIndice *Idxs = NULL;

    if (qtdIdx > 0)
    {
        Idxs = (RegistroIndice *)malloc(qtdIdx * sizeof(RegistroIndice));
        arquivo_Posiciona(arqIdx, 1);

        // leitura do arquivo
        for (int i = 0; i < qtdIdx; i++)
        {
            arquivo_LeInt(arqIdx, &Idxs[i].idPoPs);
            arquivo_LeLongLong(arqIdx, &Idxs[i].byteOffset);
        }
    }

    // marca arquivo como inconsistente durante a modificacao
    cab.status = STATUS_INCONSISTENTE;
    arquivo_inicio(arqBIN);
    Escrever_CabecalhoPoPs(arqBIN, &cab);

    arquivo_inicio(arqIdx);
    arquivo_EscreveChar(arqIdx, STATUS_INCONSISTENTE);
    fclose(arqIdx);

    for (int i = 0; i < n; i++)
    {
        int nBuscas, nUpdates;

        // leituras dos N/p parametros de busca e atualização
        // Buscas = criterios para achar os registros; Updates = campos a alterar
        scanf("%d", &nBuscas);
        Criterio Buscas[MAX_CRITERIOS], Updates[MAX_CRITERIOS];
        for (int j = 0; j < nBuscas; j++)
        {
            scanf("%s", Buscas[j].nomeCampo);
            ScanQuoteString(Buscas[j].valor);
        }

        scanf("%d", &nUpdates);
        for (int j = 0; j < nUpdates; j++)
        {
            scanf("%s", Updates[j].nomeCampo);
            ScanQuoteString(Updates[j].valor);
        }

        long long posicao = TAM_CABECALHO;
        // fixa o fim da varredura antes de comecar: registros inseridos no fim
        // durante este laco (caso "nao cabe") nao sao reprocessados
        long long limBusca = cab.proxByteOffset;

        // verificando se ha regs que possuem os parametros de busca
        while (posicao < limBusca)
        {
            long long posReg = posicao;
            RegistroPoPs regAntigo;
            arquivo_Posiciona(arqBIN, posReg);
            if (!Ler_registroPoPs(arqBIN, &regAntigo))
                break;

            // o proximo registro comeca logo apos o tamanho total deste
            posicao = posReg + regAntigo.tamanhoRegistro;

            if (regAntigo.removido == REGISTRO_REMOVIDO)
                continue;
            if (!Registro_satisfazPoPs(&regAntigo, Buscas, nBuscas))
                continue;

            // copia o registro e aplica as alteracoes na copia
            RegistroPoPs regNovo = regAntigo;
            atualiza_registro(Updates, nUpdates, &regNovo);

            int tamAntigo = regAntigo.tamanhoRegistro;
            int tamNovo = calcula_tamanho_registroPoPs(&regNovo);

            if (tamNovo <= tamAntigo)
            {
                // caso 1: cabe no mesmo espaco, sobrescreve no lugar
                // atualiza os paranmentros
                regNovo.removido = REGISTRO_NAO_REMOVIDO;
                regNovo.tamanhoRegistro = tamAntigo;
                regNovo.encadeamento = LISTA_VAZIA;

                arquivo_Posiciona(arqBIN, posReg);
                Escrever_registroPoPs(arqBIN, &regNovo);

                // verificação da chave nova
                // se o id mudou: tira a chave antiga do indice e poe a nova (mesmo offset)
                if (regAntigo.idPoPs != regNovo.idPoPs)
                {
                    if (regAntigo.idPoPs != VALOR_NULO_INT && Idxs != NULL)
                        remove_chaveIdx(Idxs, &qtdIdx, regAntigo.idPoPs);
                    if (regNovo.idPoPs != VALOR_NULO_INT)
                        insere_chaveIdx(&Idxs, &qtdIdx, regNovo.idPoPs, posReg);
                }
            }
            else
            {
                // caso 2: o novo registro nao cabe, entao remove o antigo e reinsere
                // o novo Reg é maior do que o tam disponivel
                // (remocao_logica ja tira a chave antiga do indice)
                remocao_logica(arqBIN, Idxs, &qtdIdx, &cab, posReg, tamAntigo, regAntigo.idPoPs);

                // insercao do novo reg
                // (insere_registro_worst_fit poe a chave nova no indice)
                if (!insere_registro_worst_fit(arqBIN, &cab, &regNovo, &Idxs, &qtdIdx))
                    break;
            }
        }
    }

    // voltando a consistencia
    cab.status = STATUS_CONSISTENTE;
    arquivo_inicio(arqBIN);
    Escrever_CabecalhoPoPs(arqBIN, &cab);
    fclose(arqBIN);

    // regrava o indice inteiro, ja atualizado e ordenado
    arqIdx = fopen(nomeIdx, "wb");
    if (arqIdx == NULL)
    {
        printf("Falha no processamento do arquivo.");
        free(Idxs);
        return;
    }

    arquivo_EscreveChar(arqIdx, STATUS_CONSISTENTE);
    for (int i = 0; i < qtdIdx; i++)
    {
        arquivo_EscreveInt(arqIdx, Idxs[i].idPoPs);
        arquivo_EscreveLongLong(arqIdx, Idxs[i].byteOffset);
    }

    
    fclose(arqIdx);
    free(Idxs);

    BinarioNaTela(nomeBin);
    BinarioNaTela(nomeIdx);
}
