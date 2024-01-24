#include "exit.h"

#include <stdlib.h>

#include "../../lexer/lexer.h"
#include "../../parser/parser.h"

void dexit(char *s)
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
    extern int glob;
    exit(glob);
}
