#ifndef UNSET_H
#define UNSET_H

#define _POSIX_C_SOURCE  200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <err.h>

#include "../../misc/hash_map/hash_map.h"

int unset(struct hash_map *vars, char **args);

#endif /* ! UNSET_H */
