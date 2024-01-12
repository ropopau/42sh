#include <criterion/criterion.h>
#include <stdio.h>
#include <stdlib.h>

#include "../echo/echo.h"
#include "../bool/dbool.h"

Test(Echo, TESTS)
{
    int a = 0;
    int b = 0;
    cr_expect_eq(a, b);
}

Test(Dbool, TESTS)
{
    int a = 0;
    int b = 0;
    cr_expect_eq(a, b);
}
