
buscaBinaria.c
100%
#include <stdio.h>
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

int main(int argc, char *argv[]) {
    FILE *entrada;
    if (argc != 2) 
    {
        fprintf(stderr, "Uso correto: %s <CEP>\n", argv[0]);
        return 1;
    }

    entrada = fopen("cep_ordenado.dat", "rb");
    
    if (entrada == NULL) 
    {
        fprintf(stderr, "Erro ao abrir cep_ordenado.dat\n");
        return 1;
    }

    printf("Tamanho do registro: %ld bytes\n\n", sizeof(Endereco));

    fseek(entrada, 0, SEEK_END);
    long tamanhoBytes = ftell(entrada);
    long tamanhoRegistros = tamanhoBytes / (long)sizeof(Endereco);

    long inicio = 0;
    long fim = tamanhoRegistros - 1;
    int c = 0;
    End e;
    int qt;

    while (inicio <= fim) 
    {
        long meio = (inicio + fim) / 2;
        fseek(f, meio * (long)sizeof(Endereco), SEEK_SET);
        qt = fread(&e, sizeof(Endereco), 1, f);
        c++;

        if (strncmp(argv[1], e.cep, 8) == 0) 
        {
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

    fclose(entrada);
    printf("Registros lidos: %d\n", c);
    return 0;
}
