#ifndef UNSET_H
#define UNSET_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../misc/hash_map/hash_map.h"


int unset(struct hash_map *vars, char **args);

#endif /* ! UNSET_H */
