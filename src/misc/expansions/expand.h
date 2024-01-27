#ifndef EXPAND_H
#define EXPAND_H

#include <stdbool.h>
#include <stddef.h>

#include "../hash_map/hash_map.h"

char *expand(char *oldstr, struct hash_map *vars);
#endif /* ! EXPAND_H */
