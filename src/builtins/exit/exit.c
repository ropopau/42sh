#include "../../lexer/lexer.h"
#include "exit.h"
#include <stdlib.h>
#include "../../parser/parser.h"

void dexit (void)
{
    extern int glob;
    exit(glob);
}
