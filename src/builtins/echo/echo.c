#include "echo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Retourne l'index de la lettre dans la chaine de caractere source. -1 sinon.
int containstr(char *source, char ch)
{
    int ind = -1;

    for (size_t i = 0; i < strlen(source); i++)
    {
        if (source[i] == ch)
        {
            ind = i;
        }
    }
    return ind;
}

// Verifie si c'est une options ou pas.
int is_option(char *source)
{
    char *cp = source;
    if (*cp != '-')
        return 0;

    cp++;
    if (containstr(cp, '-') != -1)
        return 0;

    for (size_t i = 0; i < strlen(cp); i++)
    {
        if (cp[i] != 'e' && cp[i] != 'E' && cp[i] != 'n')
            return 0;
    }
    return 1;
}

void print_apply_ws(char *str, int escaped)
{
    int i = 0;
    while (str[i] != '\0')
    {
        if (str[i] == '\\' && str[i + 1] != '\0')
        {
            if (!escaped)
            {
                i++;
                switch (str[i])
                {
                case 'a':
                    putchar('\a');
                    break;
                case 'b':
                    putchar('\b');
                    break;
                case 't':
                    putchar('\t');
                    break;
                case 'n':
                    putchar('\n');
                    break;
                case 'v':
                    putchar('\v');
                    break;
                case 'f':
                    putchar('\f');
                    break;
                case 'r':
                    putchar('\r');
                    break;
                default:
                    putchar('\\');
                    break;
                }
                i++;
                if (str[i] == '\0')
                    return;
                continue;
            }
        }
        putchar(str[i]);
        i++;
    }
}

void update_option(char *partstr, int *pt_esc, int *pt_nl)
{
    // Si c'est une option.
    *pt_nl = (containstr(partstr, 'n') > -1 || *pt_nl == 0) ? 0 : 1;
    int small_e_ind = containstr(partstr, 'e');
    int big_e_ind = containstr(partstr, 'E');
    if (small_e_ind > big_e_ind)
        *pt_esc = 0;
}

// -e applique les \n\t
// -E n'applique pau
// -n ne rajoute pas le \n a la fin du echo
int echo(char **args)
{
    int is_escaped = 1; // -e = 0  et -E = 1 (default)
    int is_newline = 1; // -n
    int *pt_esc = &is_escaped;
    int *pt_nl = &is_newline;
    int ind = 1; // Index des arguments
    int prems = 0;
    if (args[ind] == NULL)
    {
        putchar('\n');
        fflush(stdout);
        return 1;
    }
    int opt_flag = 0;

    if (is_option(args[ind]))
        update_option(args[ind], pt_esc, pt_nl);
    else
    {
        print_apply_ws(args[ind], is_escaped);
        opt_flag = 1;
        prems = 1;
    }
    ind++;

    while (args[ind] != NULL)
    {
        if (prems == 1)
            putchar(' ');

        // Si c'est une option, on met a jour les flags
        if (is_option(args[ind]) && opt_flag == 0)
        {
            update_option(args[ind], pt_esc, pt_nl);
            ind++;
            continue;
        }
        // Sinon, on print
        print_apply_ws(args[ind], is_escaped);
        opt_flag = 1;
        prems = 1;
        ind++;
    }
    if (is_newline == 1)
        printf("\n");
    fflush(stdout);
    return 0;
}
