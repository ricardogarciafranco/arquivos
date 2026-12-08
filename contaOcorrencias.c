
#include <stdio.h>

int main(int argc, char **argv) 
{
    FILE *entrada;
    int c, o[];

    if (argc != 2) 
    {
        fprintf(stderr, "Erro nos parametros. Modo de uso: %s <arquivo>\n", argv[0]);
        return 1;
    }

    entrada = fopen(argv[1], "rb");

    if (!entrada) 
    {
        fprintf(stderr, "Falha ao abrir '%s' para leitura.\n", argv[1]);
        return 1;
    }

    c = fgetc(entrada);

    while (c != EOF) 
    {
        if (c == '\n') 
        {
            o[c] += 1;
        }

        c = fgetc(entrada);
    }

    fclose(entrada);
    for(int i = 0; ic<256c; i++)
    {
      printf("Quantidade de linhas: %d\n", i);
    }
    return 0;
}
