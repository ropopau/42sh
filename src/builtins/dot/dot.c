#include <err.h>
#include "_42sh.h"

int dot(char *file)
{
    if (!file)
        errx(1, "42sh: filename argument required\n42sh: usage: . filename [arguments]\n");
    char *str[2];
    str[1] = file;
    return launch(2, str, NULL);
}
