#include "expand.h"
#include <stdio.h>
#include <stdlib.h>
#include "../../parser/parser.h"

static int get_varname(char *varname, char *oldstr){
    int cpt = 0;
    if (*oldstr == '{'){
        oldstr++;
        cpt++;
        while (*oldstr != '}'){
            *varname = *oldstr;
            varname++;
            oldstr++;
            cpt++;
        }
        oldstr++;
        cpt++;
    }
    else{
        while (*oldstr != '\0' && *oldstr != '\n' && *oldstr != '\"'){
            *varname = *oldstr;
            varname++;
            oldstr++;
            cpt++;
        }
    }
    return cpt;
}




// Si simple quote
// on ecrit exactement chaque caractere
// Si double quote
// on ecrit en expandant les variables avec $

char *expand(char *oldstr, struct hash_map *vars){
    char *toadd = calloc(128, 1);
    char *new_a = toadd;
    while (*oldstr != '\0'){

        // Si simple quote, ecrit tout jusqua la fermeture du quote
        if (*oldstr == '\''){
            oldstr++;
            while (*oldstr != '\''){
                *new_a = *oldstr;
                new_a++;
                oldstr++;
            }
            oldstr++;
            continue;
        }
        // Sinon si double quote, on expand les variables
        if (*oldstr == '\"'){
            oldstr++;
            while (*oldstr != '\"'){
                // Si on trouve une variable a expendre
                if (*oldstr == '$'){
                    oldstr++;
                    char *varname = calloc(128, 1);
                    int jmp = get_varname(varname, oldstr);
                    if (!is_valid_name(varname)){
                        free(varname);
                        free(toadd);
                        return NULL;
                    }
                    oldstr += jmp;
                    char *value = hash_map_get(vars, varname);
                    free(varname);
                    // on recupere la valeur a recup
                    if (value != NULL){
                        while (*value != '\0'){
                            *new_a = *value;
                            value++;
                            new_a++;
                        }
                    }
                }
            }
            oldstr++;
            continue;
        }
        *new_a = *oldstr;
        new_a++;
        oldstr++;
    }
    return toadd;
}
