#define _POSIX_C_SOURCE 200809L

#include "cd.h"

int my_cd(char **argv, struct hash_map *vars)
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
    char *old_pwd = calloc(128, 1);
    strcpy(old_pwd, getenv("PWD"));
    int is_t = 0;
    if (strcmp(dir, "-") == 0)
    {
        is_t = 1;
        dir = getenv("OLDPWD");
    }
    setenv("OLDPWD", old_pwd, 1);
    char *var_old = malloc(strlen("OLDPWD") + 1);
    strcpy(var_old, "OLDPWD");
    char *var_cur = malloc(strlen("PWD") + 1);
    strcpy(var_cur, "PWD");
    if (chdir(dir) == 0)
    {
        char *pwd = calloc(128, 1);
        strcpy(pwd, getenv("PWD"));
        // Update OLDPWD and PWD variable in the hash map
        bool updated;
        hash_map_remove(vars, "OLDPWD");
        hash_map_remove(vars, "PWD");

        hash_map_insert(vars, var_old, old_pwd, &updated);
        hash_map_insert(vars, var_cur, pwd, &updated);

        setenv("PWD", pwd, 1);
        if (is_t)
            printf("%s\n", pwd);
        return 0;
    }
    else
        errx(1, "%s: No such file of directory\n", dir);
}
