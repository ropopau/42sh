#ifndef DOT_H
#define DOT_H
#include "../../parser/parser.h"
#include "../../eval/eval.h"
#include "../../lexer/lexer.h"
#include "../../misc/hash_map/hash_map.h"
#include "../../usage/usage.h"

int dot(char *file, struct hash_map *vars);

#endif /* ! DOT_H */
