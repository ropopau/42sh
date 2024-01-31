#ifndef PARSER_H
#define PARSER_H
#include "../lexer/lexer.h"
#include "../misc/hash_map/hash_map.h"
#include "ast.h"

enum parser_status
{
    PARSER_OK,
    PARSER_UNEXPECTED_TOKEN,
};

enum parser_status parse(struct ast **res, struct lexer *, struct hash_map *);
enum parser_status parse_list(struct ast **, struct lexer *, struct hash_map *);
enum parser_status parse_and_or(struct ast **, struct lexer *,
                                struct hash_map *);
enum parser_status parse_pipeline(struct ast **, struct lexer *,
                                  struct hash_map *);
enum parser_status parse_command(struct ast **, struct lexer *,
                                 struct hash_map *);
enum parser_status parse_prefix(struct ast **, struct lexer *,
                                struct varlist *);
enum parser_status parse_redirection(struct ast **, struct lexer *);
enum parser_status parse_shell_command(struct ast **, struct lexer *,
                                       struct hash_map *);
enum parser_status parse_rule_if(struct ast **, struct lexer *,
                                 struct hash_map *);
enum parser_status parse_rule_while(struct ast **, struct lexer *,
                                    struct hash_map *);
enum parser_status parse_rule_until(struct ast **, struct lexer *,
                                    struct hash_map *);
enum parser_status parse_rule_for(struct ast **, struct lexer *,
                                    struct hash_map *);
enum parser_status parse_else_clause(struct ast **, struct lexer *,
                                     struct hash_map *);
enum parser_status parse_compound_list(struct ast **, struct lexer *,
                                       struct hash_map *);
enum parser_status parse_simple_command(struct ast **, struct lexer *,
                                        struct hash_map *);
enum parser_status parse_element(struct ast **, struct lexer *);

struct simple_command *create_simple_command(struct lexer *lexer);
void append_simple_command(struct simple_command *res, struct lexer *lexer);
void free_simple_command(struct simple_command *res);
struct list *create_list(void);
void append_list(struct list *list, struct ast *);
struct pif *create_if(void);
struct pwhile *create_while(void);
struct puntil *create_until(void);
struct co_list *create_co_list(void);
struct and_or *create_and_or(void);
struct redir *create_redir(void);
struct pfor *create_for(void);

void append_and_or(struct and_or *list, struct ast *, int ope);
void co_append_list(struct co_list *list, struct ast *ast);
struct redir *redir_value(struct lexer *lexer, struct redir *redir);
struct redir *redir_file(struct lexer *lexer, struct redir *redir);

void free_compound_list(struct co_list *list);
void free_if(struct pif *pif);
void free_while(struct pwhile *pwhile);
void free_until(struct puntil *puntil);
void free_for(struct pfor *pfor);
void free_redir(struct redir *redir);
void free_and_or(struct and_or *list);
void free_redir(struct redir *redir);

struct varlist *create_varlist(void);
void append_varlist(struct varlist *varlist, char *key, char *value);
void free_varlist(struct varlist *varlist, int only_struct);
int is_valid_name(char *str);
#endif // PARSER_H
