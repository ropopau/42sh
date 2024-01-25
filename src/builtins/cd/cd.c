#include "cd.h"

int cd(char **argv)
{
    argv++; // skip "cd command"
    const char *dir = NULL;
    if (*argv)
        dir = *argv;
    else
    {
        char *home = getenv("HOME");
        if (!home)
            home = "/";
        dir = home;
    }
    char str[128];
    getcwd(str, 128);
    int is_t = 0;
    if (strcmp(dir, "-") == 0)
    {
        is_t = 1;
        dir = getenv("OLDPWD");
    }
    if (setenv("OLDPWD", str, 1) == -1)
        errx(1, "Failed setenv OLDPWD");
    if (chdir(dir) == 0)
    {
        char str_2[128];
        getcwd(str_2, 128);
        if (setenv("PWD", str_2, 1) == -1)
            errx(1, "Failed setenv PWD");
        if (is_t)
            printf("%s\n", str_2);
        return 0;
    }
    else
        errx(1, "%s: No such file of directory\n", dir);
}
