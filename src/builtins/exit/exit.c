#include "exit.h"

#include <stdlib.h>

#include "../../lexer/lexer.h"
#include "../../misc/hash_map/hash_map.h"
#include "../../parser/parser.h"

void dexit(char *s, struct hash_map *vars)
{
    if (s)
    {
        int n = atoi(s);
        if (n > 255)
        {
            n %= 256;
        }
        exit(n);
    }
    char *ret = calloc(6, sizeof(char));
    hash_map_get(vars, "?");
    int n = atoi(ret);
    free(ret);
    exit(n);
}
