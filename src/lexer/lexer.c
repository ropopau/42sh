#include "lexer.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "token.h"

/* Nous avons decide de rajouter une free list a la structure lexer afin de
 * pouvoir free les buffer alloue plus facilement Des flags pour determiner
 * l'etat pendant le lexing (guillemet, backslash...) Des fonctions simples pour
 * ajouter et supprimer dans la free_lists ont ete implemente ci-dessous
 */

void addfront_free(struct lexer *lexer, struct token toadd)
{
    struct free_list *new = malloc(sizeof(struct free_list));
    new->actu = toadd;
    new->next = lexer->free_list;
    lexer->free_list = new;
}

static void free_free(struct free_list *a)
{
    if (a == NULL)
    {
        return;
    }
    free_free(a->next);

    if (a->actu.value != NULL)
        free(a->actu.value);

    free(a);
    return;
}

// Fonction qui cree un nouveau lexer
struct lexer *lexer_new(FILE *input)
{
    char *buf = calloc(10001, 1);
    size_t r = fread(buf, sizeof(char), 10001, input);
    if (r == 0)
    {
        free(buf);
        return NULL;
    }
    struct lexer *new = malloc(sizeof(struct lexer));
    if (!new)
        return NULL;

    new->is_quoted_simple = 0;
    new->is_quoted_double = 0;
    new->is_backslashed = 0;

    struct token token;
    token.type = TOKEN_EMPTY;
    token.value = NULL;
    struct token token2;
    token2.type = TOKEN_EMPTY;
    token2.value = NULL;

    struct free_list *free_list = malloc(sizeof(struct free_list));
    free_list->actu = token;
    free_list->next = NULL;
    new->free_list = free_list;

    new->current_tok = token;
    new->temp_tok = token2;
    buf[r - 1] = '\0';
    new->input = buf;
    new->pos = 0;

    return new;
}

// free le lexer
void lexer_free(struct lexer *lexer)
{
    free_free(lexer->free_list);
    free(lexer->input);
    free(lexer);
}

// Genere un nouveau token avec une valeur.
struct token new_tok(enum token_type type, char *value)
{
    struct token token;
    token.type = type;
    token.value = value;
    return token;
}
// ========= FIN FONCTION ANNEXES =========

// Lis le prochain token et deplace le curseur apres
// Renvoie le token lu
// Nous avons suivie la SCL
struct token parse_input_for_tok(struct lexer *lexer)
{
    int new_word = 1;
    while (1)
    {
        char actu = lexer->input[lexer->pos];
        int res_end = set_start(lexer, &new_word);
        if (res_end == 1)
            return lexer->current_tok;
        if (!lexer->is_backslashed && !lexer->is_quoted_simple
            && !lexer->is_quoted_double)
        {
            int res1 = 0;
            res1 |= set_redir(lexer);
            if (res1 > 1)
                continue;
            res1 |= set_oper(lexer);
            if (res1 > 1)
                continue;
            res1 |= set_stats(lexer);
            if (res1 == 0)
                res1 |= set_spe1(lexer);
            if (res1 == 1)
                return lexer->current_tok;
            if (res1 > 1)
                continue;
        }
        if (lexer->is_backslashed)
        {
            lexer->is_backslashed = 0;
            lexer->current_tok.value[strlen(lexer->current_tok.value)] = actu;
            lexer->pos++;
            continue;
        }
        int res2 = 0;
        res2 |= set_stats(lexer);
        if (res2 > 1)
            continue;
        res2 |= set_spe2(lexer);
        if (res2 == 1)
            return lexer->current_tok;
        if (res2 > 1)
            continue;
        set_new(lexer);
    }
}

// recupere seulement le jeton sans avancer dans le input




struct token double_lexer_peek(struct lexer *lexer)
{
    char *temp_input = lexer->input;
    int temp_pos = lexer->pos;
    struct token temptok = lexer->current_tok;
    struct token temptok2 = lexer->temp_tok;

    parse_input_for_tok(lexer);
    struct token tmp = parse_input_for_tok(lexer);

    lexer->pos = temp_pos;
    lexer->input = temp_input;
    lexer->current_tok = temptok;
    lexer->temp_tok = temptok2;
    return tmp;
}



struct token lexer_peek(struct lexer *lexer)
{
    char *temp_input = lexer->input;
    int temp_pos = lexer->pos;
    struct token temptok = lexer->current_tok;
    struct token temptok2 = lexer->temp_tok;

    struct token tmp = parse_input_for_tok(lexer);

    lexer->pos = temp_pos;
    lexer->input = temp_input;
    lexer->current_tok = temptok;
    lexer->temp_tok = temptok2;
    return tmp;
}

// Deplace le curseur et met a jour le token
struct token lexer_pop(struct lexer *lexer)
{
    if (lexer->current_tok.type == TOKEN_EOF)
    {
        return lexer->current_tok;
    }
    if (lexer->temp_tok.type == TOKEN_EOF)
    {
        lexer->current_tok = lexer->temp_tok;
        lexer->temp_tok = new_tok(TOKEN_EOF, NULL);
        return lexer->current_tok;
    }
    struct token tmp = parse_input_for_tok(lexer);
    return tmp;
}
