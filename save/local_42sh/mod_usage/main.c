#include "usage.h"

FILE* create_input(int,char *[]);

void my_print(FILE *file)
{
    fseek(file, SEEK_SET, 0);
    int c = fgetc(file);
    if (c == 0 || c == EOF)
    {
        printf("error ici\n");
        return;
    }

    while (c != EOF)
    {
        printf("char : %c\n", c);
        c = fgetc(file);
    }
}


int main(int argc, char *argv[])
{
    FILE *file = create_input(argc, argv);
    if (file == NULL)
    {
        return 2;
    }
    my_print(file);
    fclose(file);
}
