#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "../bool/dbool.h"
#include "../echo/echo.h"

Test(Echo, noargs, .init = cr_redirect_stdout)
{
    char *args[2] = { "echo", NULL };
    int a = echo(args);
    char *expected_str = "\n";

    cr_assert_stdout_eq_str(expected_str);
}

Test(Echo, optionandbadoption1, .init = cr_redirect_stdout)
{
    char *args[4] = { "echo", "-nE", "-nEx" ,NULL };
    int a = echo(args);
    char *expected_str = "-nEx";

    cr_assert_stdout_eq_str(expected_str);
}

Test(Echo, badoption1, .init = cr_redirect_stdout)
{
    char *args[3] = { "echo", "-nEx" ,NULL };
    int a = echo(args);
    char *expected_str = "-nEx\n";

    cr_assert_stdout_eq_str(expected_str);
}

Test(Echo, badoption2, .init = cr_redirect_stdout)
{
    char *args[4] = { "echo", "-x", NULL };
    int a = echo(args);
    char *expected_str = "-x\n";

    cr_assert_stdout_eq_str(expected_str);
}


Test(Echo, simple, .init = cr_redirect_stdout)
{
    char *args[4] = { "echo", "pypy", "popo", NULL };
    int a = echo(args);
    char *expected_str = "pypy popo\n";
    cr_assert_stdout_eq_str(expected_str);
}

Test(Echo, n_option, .init = cr_redirect_stdout)
{
    char *args[5] = { "echo", "-n", "pypy", "popo", NULL };
    int a = echo(args);
    char *expected_str = "pypy popo";

    cr_assert_stdout_eq_str(expected_str);
}

Test(Echo, e_option, .init = cr_redirect_stdout)
{
    char *args[4] = { "echo", "-e", "pypy\\npopo", NULL };
    int a = echo(args);
    char *expected_str = "pypy\npopo\n";
    cr_assert_stdout_eq_str(expected_str);
}

Test(Echo, E_option, .init = cr_redirect_stdout)
{
    char *args[4] = { "echo", "-E", "pypy\\npopo", NULL };
    int a = echo(args);
    char *expected_str = "pypy\\npopo\n";
    cr_assert_stdout_eq_str(expected_str);
}

Test(Echo, last_e, .init = cr_redirect_stdout)
{
    char *args[4] = { "echo", "-nEeEEEEEEeeeEe", "pypy\\n\\n\\npopo", NULL };
    int a = echo(args);
    char *expected_str = "pypy\n\n\npopo";
    cr_assert_stdout_eq_str(expected_str);
}

Test(Echo, last_E, .init = cr_redirect_stdout)
{
    char *args[4] = { "echo", "-EEEEEEEEeeeEEeE", "pypy\\n\\n\\npopo", NULL };
    int a = echo(args);

    char *expected_str = "pypy\\n\\n\\npopo\n";
    cr_assert_stdout_eq_str(expected_str);
}

Test(DBOOL, TRUE)
{
    cr_assert_eq(dtrue(), 0);
}

Test(DBOOL, FALSE)
{
    cr_assert_eq(dfalse(), 1);
}
