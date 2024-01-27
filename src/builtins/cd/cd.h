#ifndef CD_H
#define CD_H

#include "../../misc/hash_map/hash_map.h"
#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int my_cd(char **argv, struct hash_map *vars);

#endif /* ! CD_H */
