#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_BLOCOS 8

struct _Endereco 
{
    char logradouro[72];
    char bairro[72];
    char cidade[72];
    char uf[72];
    char sigla[2];
    char cep[8];
    char lixo[2];
};
typedef struct _Endereco End;

int compara(const void *e1, const void *e2) 
{
    return strncmp(((const Endereco *)e1)->cep, ((const Endereco *)e2)->cep, 8);
}

void intercala_arquivos(const char *nome_a, const char *nome_b, const char *nome_saida) 
{
    FILE *a = fopen(nome_a, "rb");
    FILE *b = fopen(nome_b, "rb");
    FILE *saida = fopen(nome_saida, "wb");

    if (a == NULL || b == NULL || saida == NULL) 
    {
        fprintf(stderr, "Erro ao abrir arquivos na intercalacao.\n");
        if (a != NULL) fclose(a);
        if (b != NULL) fclose(b);
        if (saida != NULL) fclose(saida);
        exit(1);
    }

    End ea, eb;
    size_t leu_a = fread(&ea, sizeof(Endereco), 1, a);
    size_t leu_b = fread(&eb, sizeof(Endereco), 1, b);

    while (leu_a == 1 && leu_b == 1) {
        if (compara(&ea, &eb) <= 0) {
            fwrite(&ea, sizeof(Endereco), 1, saida);
            leu_a = fread(&ea, sizeof(Endereco), 1, a);
        } else {
            fwrite(&eb, sizeof(Endereco), 1, saida);
            leu_b = fread(&eb, sizeof(Endereco), 1, b);
        }
    }

    while (leu_a == 1) {
        fwrite(&ea, sizeof(Endereco), 1, saida);
        leu_a = fread(&ea, sizeof(Endereco), 1, a);
    }

    while (leu_b == 1) {
        fwrite(&eb, sizeof(Endereco), 1, saida);
        leu_b = fread(&eb, sizeof(Endereco), 1, b);
    }

    fclose(a);
    fclose(b);
    fclose(saida);
}

int main(int argc, char *argv[]) 
{
    FILE *entrada, *saida;
    entrada = fopen("cep.dat", "rb");
    if (entrada == NULL) 
    {
        fprintf(stderr, "Erro ao abrir cep.dat\n");
        return 1;
    }

    fseek(entrada, 0, SEEK_END);
    long tamanhoBytes = ftell(entrada);
    rewind(entrada);

    long tamanhoRegistros = tamanhoBytes / (long)sizeof(Endereco);
    if (tamanhoRegistros == 0) 
    {
        FILE *f = fopen("cep_ordenado.dat", "wb");
        if (f != NULL) 
        {
          fclose(f);
        }
        fclose(entrada);
        return 0;
    }

    long base = tamanhoRegistros / NUM_BLOCOS;
    long resto = tamanhoRegistros % NUM_BLOCOS;
    char nomes_atuais[NUM_BLOCOS][64];

    for (int i = 0; i < NUM_BLOCOS; i++) 
    {
        long qtd = base + (i < resto ? 1 : 0);
        snprintf(nomes_atuais[i], sizeof(nomes_atuais[i]), "bloco_%d.dat", i);

        End *buffer = NULL;
        if (qtd > 0) 
            {
            buffer = (End*)malloc((size_t)qtd * sizeof(Endereco));
            if (buffer == NULL) 
            {
                fprintf(stderr, "Falha de alocacao de memoria no bloco %d\n", i);
                fclose(entrada);
                return 1;
            }

            size_t lidos = fread(buffer, sizeof(End), (size_t)qtd, entrada);
            if (lidos != (size_t)qtd) 
            {
                fprintf(stderr, "Erro ao ler registros do bloco %d\n", i);
                free(buffer);
                fclose(entrada);
                return 1;
            }

            qsort(buffer, (size_t)qtd, sizeof(Endereco), compara);
        }

        saida = fopen(nomes_atuais[i], "wb");
        if (out_bloco == NULL) 
        {
            fprintf(stderr, "Erro ao criar %s\n", nomes_atuais[i]);
            free(buffer);
            fclose(entrada);
            return 1;
        }

        if (qtd > 0) 
        {
            fwrite(buffer, sizeof(End), (size_t)qtd, saida);
        }

        fclose(saida);
        free(buffer);
    }

    fclose(entrada);

    int qtd_arquivos = NUM_BLOCOS;
    int etapa = 1;

    while (qtd_arquivos > 1) 
    {
        int proxima_qtd = qtd_arquivos / 2;
        char proximos_nomes[NUM_BLOCOS][64];

        for (int par = 0; par < proxima_qtd; par++) 
        {
            const char *arq_esq = nomes_atuais[par * 2];
            const char *arq_dir = nomes_atuais[par * 2 + 1];

            if (proxima_qtd == 1) 
            {
                snprintf(proximos_nomes[par], sizeof(proximos_nomes[par]), "cep_ordenado.dat");
            } else 
            {
                snprintf(proximos_nomes[par], sizeof(proximos_nomes[par]),
                         "merge_e%d_b%d.dat", etapa, par);
            }

            intercala_arquivos(arq_esq, arq_dir, proximos_nomes[par]);

            remove(arq_esq);
            remove(arq_dir);
        }

        for (int i = 0; i < proxima_qtd; i++) 
        {
            snprintf(nomes_atuais[i], sizeof(nomes_atuais[i]), "%s", proximos_nomes[i]);
        }

        qtd_arquivos = proxima_qtd;
        etapa++;
    }

    printf("Arquivo ordenado gerado em cep_ordenado.dat\n");
    return 0;
}
