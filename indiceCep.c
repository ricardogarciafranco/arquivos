
buscaBinariaIndice.c
100%
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Endereco 
{
    char logradouro[72];
    char bairro[72];
    char cidade[72];
    char uf[72];
    char sigla[2];
    char cep[8];
    char lixo[2];
};
typedef struct Endereco End;

struct Indice 
{
    char cep[8];
    long posicao;
};
typedef struct Indice Ind;

int main(int argc, char *argv[]) 
{
    FILE *entrada, *f;
    if (argc != 2) 
    {
        fprintf(stderr, "Sintaxe: %s <CEP>\n", argv[0]);
        return 1;
    }

    entrada = fopen("indiceCep.dat", "rb");
    if (f == NULL) 
    {
        fprintf(stderr, "Falha ao abrir indiceCep.dat\n");
        return 1;
    }

    f = fopen("cep.dat", "rb");
    if (fonte == NULL) {
        fprintf(stderr, "Falha ao abrir cep.dat\n");
        fclose(f);
        return 1;
    }

    printf("Tamanho da estrutura Indice: %ld bytes\n\n", sizeof(Indice));

    fseek(entrada, 0, SEEK_END);
    long tamanhoBytes = ftell(entrada);
    long tamanhoRegistros = tamanhoBytes / (long)sizeof(Indice);

    long inicio = 0;
    long fim = tamanhoRegistros - 1;
    int c = 0;
    End e;
    Ind i;


    while (inicio <= fim) 
    {
        long meio = (inicio + fim) / 2;
        fseek(f, meio * (long)sizeof(Indice), SEEK_SET);
        fread(&e, sizeof(Indice), 1, f);
        c++;

        if (strncmp(argv[1], e.cep, 8) == 0) 
        {
            fseek(fonte, i.posicao, SEEK_SET);
            fread(&r, sizeof(Endereco), 1, fonte);
            printf("%.72s\n%.72s\n%.72s\n%.72s\n%.2s\n%.8s\n", e.logradouro, e.bairro, e.cidade, e.uf, e.sigla, e.cep);
            break;
        } else if (strncmp(argv[1], e.cep, 8) > 0) 
        {
            inicio = meio + 1;
        } else 
        {
            fim = meio - 1;
        }
    }

    fclose(fonte);
    fclose(f);
    printf("Total de leituras no indice: %d\n", c);
    return 0;
}
