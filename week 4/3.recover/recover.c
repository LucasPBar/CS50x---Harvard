#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    // Verifica se o número de argumentos é válido
    if (argc != 2)
    {
        printf("Usage: ./recover image\n");
        return 1;
    }

    // Abre o arquivo de entrada
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    // Cria variáveis necessárias
    BYTE buffer[512];
    FILE *output = NULL;
    int file_count = 0;
    char filename[8];

    // Lê o arquivo até o fim
    while (fread(buffer, sizeof(BYTE), 512, input) == 512)
    {
        // Verifica se encontrou um novo JPEG
        bool is_jpeg = buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
                       (buffer[3] & 0xf0) == 0xe0;

        // Se encontrou um novo JPEG
        if (is_jpeg)
        {
            // Fecha o arquivo anterior (se houver)
            if (output != NULL)
            {
                fclose(output);
            }

            // Cria novo arquivo para o JPEG encontrado
            sprintf(filename, "%03i.jpg", file_count);
            output = fopen(filename, "w");
            file_count++;
        }

        // Se já encontrou um JPEG, grava o bloco no arquivo
        if (output != NULL)
        {
            fwrite(buffer, sizeof(BYTE), 512, output);
        }
    }

    // Fecha arquivos restantes
    if (output != NULL)
    {
        fclose(output);
    }
    fclose(input);

    return 0;
}
