#include <criterion/criterion.h>
#include <stdio.h>
#include <stdlib.h>


Test(FUNCT, FUNCT)
{
    int a = 0;
    cr_expect_eq(a, 1);
}
