#include "echo.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

// Retourne l'index de la lettre dans la chaine de caractere source. -1 sinon.
int containstr(char *source, char ch){
    int ind = -1;

    for (int i = 0; i < strlen(source); i++){
        if (source[i] == ch)
        {
            ind = i;
            break;
        }
    }
    return ind;
}


// Verifie si c'est une options ou pas.
int is_option(char *source){
    char *cp = source;
    if (*cp != '-')
        return 0;

    cp++;
    if (containstr(cp, '-') != -1)
        return 0;

    return 1;
}

void print_apply_ws(char *str, int escaped){
    int i = 0;
    while (str[i] != '\0'){

        if (str[i] == '\\'){
            
            // Si les whitespace ne sont escaped
            if (!escaped){
                // On verifie le suivant
                char act = str[i + 1];
                if (act == '\0')
                    return;
                i++;
                switch (str[i + 1]){
                    case 'a':
                        act = '\a';
                        break;
                    case 'b':
                        act = '\b';
                        break;
                    case 't':
                        act = '\t';
                        break;
                    case 'n':
                        act = '\n';
                        break;
                    case 'v':
                        act = '\v';
                        break;
                    case 'f':
                        act = '\f';
                        break;
                    case 'r':
                        act = '\r';
                        break;
                    default:
                        // Si pas un whitespace,
                        putchar('\\');
                        i--;
                        break;
                }

                i++;
                if (act == '\0')
                    return;
                putchar(act);
            }
        }
        putchar(str[i]);
        i++;
    }




}
// -e applique les \n\t 
// -E n'applique pas
// -n ne rajoute pas le \n a la fin du echo
int echo(char **args){
    int is_escaped = 0; // -e = 0  et -E = 1 (default)
    int is_newline = 1; // -n
    int ind = 1; // Index des arguments
    
    // Si c'est une option.
    if (is_option(args[ind])){
        is_newline = containstr(args[ind], 'n');
    



    }


    // Si rien a afficher.
    if (args[ind] == NULL)
        return 0;
    
    print_apply_ws(args[ind], is_escaped);
    ind++;

    while (args[ind] != NULL){
        print_apply_ws(args[ind], is_escaped);
        ind++;
    }
    if (is_newline == 1)
        printf("\n");
    return 0;
}
