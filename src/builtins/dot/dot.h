#ifndef DOT_H
#define DOT_H
#include "../../eval/eval.h"
#include "../../lexer/lexer.h"
#include "../../parser/parser.h"
#include "../../usage/usage.h"

#include "../../misc/hash_map/hash_map.h"

int dot(char *file, struct hash_map *vars);

#endif /* ! DOT_H */
