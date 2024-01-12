#include <criterion/criterion.h>
#include <stdio.h>
#include <stdlib.h>

#include "../echo/echo.h"
#include "../bool/dbool.h"

Test(Echo, simple)
{
    char *args[3] = {"echo", "pypy", "popo"}
    int a = echo(args);
    char buf[64];
    char c;
    size_t ind = 0;
    while ((c = fgetc(stdout)) != '\n'){
        if (c == EOF)
            break;
        buf[ind] = c;
        ind++;
    }
    buf[ind] = '\0'


    int rescmp = strcmp("pypy popo\n", buf)
    cr_expect_eq(rescmp, 0);
}


Test(Echo, n_option)
{
    char *args[4] = {"echo", "-n", "pypy", "popo"}
    int a = echo(args);
    char buf[64];
    char c;
    size_t ind = 0;
    while ((c = fgetc(stdout)) != '\n'){
        if (c == EOF)
            break;
        buf[ind] = c;
        ind++;
    }
    buf[ind] = '\0'


    int rescmp = strcmp("pypy popo", buf)
    cr_expect_eq(rescmp, 0);
}


Test(Echo, e_option)
{
    char *args[3] = {"echo", "-e", "pypy\npopo"}
    int a = echo(args);
    char buf[64];
    char c;
    size_t ind = 0;
    while ((c = fgetc(stdout)) != '\n'){
        if (c == EOF)
            break;
        buf[ind] = c;
        ind++;
    }
    buf[ind] = '\0'

    int rescmp = strcmp("pypy\npopo\n", buf)
    cr_expect_eq(rescmp, 0);
}


Test(Echo, E_option)
{
    char *args[3] = {"echo", "-E", "pypy\npopo"}
    int a = echo(args);
    char buf[64];
    char c;
    size_t ind = 0;
    while ((c = fgetc(stdout)) != '\n'){
        if (c == EOF)
            break;
        buf[ind] = c;
        ind++;
    }
    buf[ind] = '\0'


    int rescmp = strcmp("pypy\\npopo\n", buf)
    cr_expect_eq(rescp, 0);
}

Test(Echo, last_e)
{
    char *args[3] = {"echo", "-nEeEEEEEEeeeEe", "pypy\n\n\npopo"}
    int a = echo(args);
    char buf[64];
    char c;
    size_t ind = 0;
    while ((c = fgetc(stdout)) != '\n'){
        if (c == EOF)
            break;
        buf[ind] = c;
        ind++;
    }
    buf[ind] = '\0'


    int rescmp = strcmp("pypy\n\n\npopo", buf)
    cr_expect_eq(rescp, 0);
}

Test(Echo, last_E)
{
    char *args[3] = {"echo", "-EEEEEEEEeeeEEeE", "pypy\n\n\npopo"}
    int a = echo(args);
    char buf[64];
    char c;
    size_t ind = 0;
    while ((c = fgetc(stdout)) != '\n'){
        if (c == EOF)
            break;
        buf[ind] = c;
        ind++;
    }
    buf[ind] = '\0'


    int rescmp = strcmp("pypy\\n\\n\\npopo", buf)
    cr_expect_eq(rescp, 0);
}
