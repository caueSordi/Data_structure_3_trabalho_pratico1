#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fornecidas.h"
#include "registroconexao.h"
#include "arquivos.h"
#include "busca.h"
#include "funcoes.h"


// Funcao 5: remocao logica, percorre arquivo e marca REGISTRO_REMOVIDO
int funcao_DELETE(char *nomeBin)
{
    int n;
    scanf("%d", &n);

    FILE *arqBIN = fopen(nomeBin, "rb+");
    if (arqBIN == NULL)
    {
        printf("Falha no processamento do arquivo.\n");
        return 1;
    }

    CabecalhoConexao cab;
    if (!Ler_CabecalhoConexao(arqBIN, &cab) || cab.status == STATUS_INCONSISTENTE)
    {
        printf("Falha no processamento do arquivo.\n");
        fclose(arqBIN);
        return 1;
    }

    // marca arquivo como inconsistente durante a modificacao
    cab.status = '0';
    arquivo_PosCabecalho(arqBIN);
    fseek(arqBIN, 0, SEEK_SET);
    Escrever_CabecalhoConexao(arqBIN, &cab);

    // Leitura das buscas
    for (int i = 0; i < n; i++)
    {
        int nCriterios;
        scanf("%d", &nCriterios);

        char nomeCampo[5][20];
        char valorCampo[5][50];

        // Lendo os criterios desta busca
        for (int j = 0; j < nCriterios; j++)
        {
            scanf("%s", nomeCampo[j]);
            if (strcmp(nomeCampo[j], "unidadeMedida") == 0)
                ScanQuoteString(valorCampo[j]);
            else
                scanf("%s", valorCampo[j]);
        }

        // --- LOOP SEQUENCIAL (Bypassa qualquer bug do Ler_registro_rrn) ---
        arquivo_PosCabecalho(arqBIN);
        int rrn = 0;

        while (rrn < cab.proxRNN)
        {
            long pos_atual = ftell(arqBIN); // salva a posicao exata do disco
            RegistroConexao reg;

            // Ler_registro normal (sequencial) funciona perfeitamente!
            if (!Ler_registroConexao(arqBIN, &reg))
                break;

            if (reg.removido == REGISTRO_REMOVIDO)
            {
                rrn++;
                continue;
            }

            // Checagem blindada
            int match = 1;
            for (int j = 0; j < nCriterios; j++)
            {
                if (strcmp(nomeCampo[j], "idPoPs") == 0)
                {
                    if (reg.IDPoPs != atoi(valorCampo[j]))
                        match = 0;
                }
                else if (strcmp(nomeCampo[j], "idPoPsConectado") == 0)
                {
                    if (reg.IDPoPs_Conectado != atoi(valorCampo[j]))
                        match = 0;
                }
                else if (strcmp(nomeCampo[j], "velocidade") == 0)
                {
                    if (reg.velocidade != atoi(valorCampo[j]))
                        match = 0;
                }
                else if (strcmp(nomeCampo[j], "unidadeMedida") == 0)
                {
                    if (reg.unidade_medida != valorCampo[j][0])
                        match = 0;
                }
            }

            if (!match)
            {
                rrn++;
                continue;
            }

            // --- REMOCAO ---
            reg.removido = REGISTRO_REMOVIDO;
            reg.encadeamento_pilha = cab.topoPilha;
            cab.topoPilha = rrn;
            cab.nroRegRem++;
            // nroPares PERMANECE INTACTO E OS DADOS TAMBEM!

            // Retorna o ponteiro para reescrever SOMENTE este registro
            fseek(arqBIN, pos_atual, SEEK_SET);
            Escrever_registroConexao(arqBIN, &reg);

            rrn++;
        }
    }

    // finalizou remocoes: arquivo volta a ficar consistente
    cab.status = '1';
    fseek(arqBIN, 0, SEEK_SET);
    Escrever_CabecalhoConexao(arqBIN, &cab);

    fclose(arqBIN);
    BinarioNaTela(nomeBin);
    return 0;
}