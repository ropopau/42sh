#include <criterion/criterion.h>
#include <stdio.h>
#include <stdlib.h>

#include "../usage.h"

Test(usage, usage)
{
    int a = 0;
    cr_expect_eq(a, 0);
}

