#include "lexer.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "token.h"

struct lexer *lexer_new(FILE *input)
{
    char *buf = malloc(10001);
    size_t r = fread(buf, sizeof(char), 10001, input);
    if (r == 0)
        return NULL;
    struct lexer *new = malloc(sizeof(struct lexer));
    if (!new)
        return NULL;
    buf[r - 1] = '\0';
    new->input = malloc(10001);
    strcpy(new->input, buf);
    new->pos = 0;
    free(buf);
    return new;
}

void lexer_free(struct lexer *lexer)
{
    if (lexer->current_tok.type == TOKEN_WORDS
        || lexer->current_tok.type == TOKEN_APO
        || lexer->current_tok.type == TOKEN_REDIR
        || lexer->current_tok.type == TOKEN_OP)
        free(lexer->current_tok.value);
    free(lexer->input);
    free(lexer);
}

static int check_apo(struct lexer *lexer)
{
    int start_pos = lexer->pos;
    lexer->pos++;
    while (strncmp("'", &lexer->input[lexer->pos], 1) != 0)
    {
        lexer->pos++;
        if (lexer->pos > strlen(lexer->input) + 1)
        {
            lexer->pos = start_pos;
            return 0;
        }
    }
    lexer->pos = start_pos;
    return 1;
}

static void value(struct lexer *lexer, struct token *token)
{
    if (token->type == TOKEN_APO)
        lexer->pos++;
    int start_pos = lexer->pos;
    lexer->pos++;
    int len = 1;
    if (token->type == TOKEN_OP)
    {
        lexer->pos++;
        len++;
    }
    if (token->type == TOKEN_APO)
    {
        if (lexer->input[lexer->pos] == '\0')
        {
            lexer->pos--;
            len--;
        }
        while (strncmp("'", &lexer->input[lexer->pos], 1) != 0
               && lexer->input[lexer->pos] != '\0')
        {
            lexer->pos++;
            len++;
        }
        lexer->pos++;
    }
    else if (token->type == TOKEN_REDIR)
    {
        if (lexer->input[lexer->pos] == '>' || lexer->input[lexer->pos] == '<'
            || lexer->input[lexer->pos] == '&'
            || lexer->input[lexer->pos] == '|')
        {
            lexer->pos++;
            len++;
        }
    }
    else if (token->type == TOKEN_WORDS)
    {
        while (lexer->input[lexer->pos] != ' '
               && lexer->input[lexer->pos] != '\n'
               && lexer->input[lexer->pos] != '\0'
               && lexer->input[lexer->pos] != ';'
               && lexer->input[lexer->pos] != '<'
               && lexer->input[lexer->pos] != '>')
        {
            lexer->pos++;
            len++;
        }
    }
    char *new = malloc(len + 1);
    new[len] = '\0';
    strncpy(new, &lexer->input[start_pos], len);
    token->value = new;
}

static void skip(struct lexer *lexer)
{
    while (lexer->input[lexer->pos] == ' ')
        lexer->pos++;
}

static int com(struct lexer *lexer)
{
    if (lexer->input[lexer->pos] == '#')
    {
        if (lexer->pos == 0 || lexer->input[lexer->pos - 1] == ' '
            || lexer->input[lexer->pos - 1] == '\n')
        {
            while (lexer->input[lexer->pos] != '\n'
                   && lexer->input[lexer->pos] != '\0')
                lexer->pos++;
            if (lexer->input[lexer->pos] == '\n')
            {
                lexer->pos++;
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

static int is_spe(struct lexer *lexer, char *tok, int length)
{
    int lexer_ind = lexer->pos;
    for (int i = 0; i < length; i++)
    {
        if (tok[i] != lexer->input[lexer_ind])
            return 0;
        lexer_ind++;
    }
    if (lexer->input[lexer->pos + length] == '\0'
        || lexer->input[lexer->pos + length] == '\n'
        || lexer->input[lexer->pos + length] == ' '
        || lexer->input[lexer->pos + length] == ';')
        return 1;
    if (length == 1)
        return 1;
    return 0;
}

static int verif_spe(struct token *token, struct lexer *lexer)
{
    if (is_spe(lexer, "then", 4))
    {
        token->type = TOKEN_THEN;
        lexer->pos += 4;
        return 1;
    }
    else if (is_spe(lexer, "elif", 4))
    {
        token->type = TOKEN_ELIF;
        lexer->pos += 4;
        return 1;
    }
    else if (is_spe(lexer, "else", 4))
    {
        token->type = TOKEN_ELSE;
        lexer->pos += 4;
        return 1;
    }
    else if (is_spe(lexer, "if", 2))
    {
        token->type = TOKEN_IF;
        lexer->pos += 2;
        return 1;
    }
    else if (is_spe(lexer, "fi", 2))
    {
        token->type = TOKEN_FI;
        lexer->pos += 2;
        return 1;
    }
    else if (is_spe(lexer, "'", 1))
    {
        if (check_apo(lexer) == 0)
        {
            token->type = TOKEN_ERROR;
            token->value = "unexpected EOF while looking for matching `''\n";
        }
        else
        {
            token->type = TOKEN_APO;
            value(lexer, token);
        }
        return 1;
    }
    else if (is_spe(lexer, "<", 1) || is_spe(lexer, ">", 1))
    {
        token->type = TOKEN_REDIR;
        value(lexer, token);
        return 1;
    }
    return 0;
}

static int verif_spe2(struct token *token, struct lexer *lexer)
{
    if (is_spe(lexer, "&&", 2) || is_spe(lexer, "||", 2))
    {
        token->type = TOKEN_OP;
        value(lexer, token);
        return 1;
    }
    else if (is_spe(lexer, "|", 1))
    {
        token->type = TOKEN_PIPE;
        lexer->pos++;
        while (lexer->input[lexer->pos] == '\n')
            lexer->pos++;
        return 1;
    }
    else if (is_spe(lexer, "while", 5))
    {
        token->type = TOKEN_WHILE;
        lexer->pos += 5;
        return 1;
    }
    else if (is_spe(lexer, "until", 5))
    {
        token->type = TOKEN_UNTIL;
        lexer->pos += 5;
        return 1;
    }
    else if (is_spe(lexer, "do", 2))
    {
        token->type = TOKEN_DO;
        lexer->pos += 2;
        return 1;
    }
    else if (is_spe(lexer, "done", 4))
    {
        token->type = TOKEN_DONE;
        lexer->pos += 4;
        return 1;
    }
    else if (is_spe(lexer, "for", 3))
    {
        token->type = TOKEN_FOR;
        lexer->pos += 3;
        return 1;
    }
    return 0;
}

struct token parse_input_for_tok(struct lexer *lexer)
{
    skip(lexer);
    int start_pos = lexer->pos;
    int c = com(lexer);
    struct token token;
    if (lexer->pos > strlen(lexer->input) + 1)
    {
        token.type = TOKEN_ERROR;
        fprintf(stderr, "taille de l'input depasse\n");
    }

    struct token *pt_token = &token;
    if (verif_spe(pt_token, lexer))
        return token;
    if (verif_spe2(pt_token, lexer))
        return token;
    else if (lexer->input[lexer->pos] == ';')
    {
        token.type = TOKEN_PV;
        lexer->pos++;
    }
    else if (lexer->input[lexer->pos] == '\n')
    {
        token.type = TOKEN_BN;
        lexer->pos++;
    }
    else if (lexer->input[lexer->pos] == '\0')
    {
        token.type = TOKEN_EOF;
        if (c == 1)
            lexer->pos = start_pos;
    }
    else if (lexer->input[lexer->pos] == '!')
    {
        token.type = TOKEN_NEGA;
        lexer->pos++;
    }
    else
    {
        token.type = TOKEN_WORDS;
        value(lexer, &token);
    }
    return token;
}

struct token lexer_peek(struct lexer *lexer)
{
    struct token tmp = parse_input_for_tok(lexer);
    if (tmp.type != TOKEN_ERROR && tmp.type != TOKEN_EOF)
    {
        if (tmp.type == TOKEN_IF || tmp.type == TOKEN_FI || tmp.type == TOKEN_DO
            || tmp.type == TOKEN_OP)
        {
            lexer->pos -= 2;
            while (lexer->pos != 0 && lexer->input[lexer->pos - 1] == ' ')
                lexer->pos--;
        }
        else if (tmp.type == TOKEN_FOR)
        {
            lexer->pos -= 3;
            while (lexer->pos != 0 && lexer->input[lexer->pos - 1] == ' ')
                lexer->pos--;
        }
        else if (tmp.type == TOKEN_THEN || tmp.type == TOKEN_ELIF
                 || tmp.type == TOKEN_ELSE || tmp.type == TOKEN_DONE)
        {
            lexer->pos -= 4;
            while (lexer->pos != 0 && lexer->input[lexer->pos - 1] == ' ')
                lexer->pos--;
        }
        else if (tmp.type == TOKEN_WHILE || tmp.type == TOKEN_UNTIL)
        {
            lexer->pos -= 5;
            while (lexer->pos != 0 && lexer->input[lexer->pos - 1] == ' ')
                lexer->pos--;
        }
        else if (tmp.type == TOKEN_WORDS)
        {
            while (lexer->input[lexer->pos - 1] == ' ' && lexer->pos != 0)
                lexer->pos--;
            while (lexer->pos != 0 && lexer->input[lexer->pos - 1] != ' '
                   && lexer->input[lexer->pos - 1] != ';'
                   && lexer->input[lexer->pos - 1] != '\n'
                   && lexer->input[lexer->pos - 1] != '|'
                   && lexer->input[lexer->pos - 1] != '&'
                   && lexer->input[lexer->pos - 1] != '>'
                   && lexer->input[lexer->pos - 1] != '<')
                lexer->pos--;
        }
        else if (tmp.type == TOKEN_REDIR)
        {
            lexer->pos--;
            if (lexer->input[lexer->pos - 1] != '>'
                || lexer->input[lexer->pos - 1] != '<')
                lexer->pos--;
        }
        else if (tmp.type == TOKEN_APO)
        {
            lexer->pos--;
            lexer->pos--;
            while (lexer->pos != 0
                   && strncmp(&lexer->input[lexer->pos - 1], "'", 1) != 0)
                lexer->pos--;
            lexer->pos--;
            if (strcmp(tmp.value, "") == 0)
                lexer->pos++;
        }
        else if (tmp.type == TOKEN_PIPE)
        {
            while (lexer->pos != 0 && lexer->input[lexer->pos - 1] != '|')
                lexer->pos--;
            lexer->pos--;
        }
        else
            lexer->pos--;
    }
    if (tmp.type == TOKEN_WORDS || tmp.type == TOKEN_APO
        || tmp.type == TOKEN_REDIR || tmp.type == TOKEN_OP)
        free(tmp.value);
    return tmp;
}

struct token lexer_pop(struct lexer *lexer)
{
    struct token tmp = parse_input_for_tok(lexer);
    if (lexer->current_tok.type == TOKEN_WORDS
        || lexer->current_tok.type == TOKEN_APO
        || lexer->current_tok.type == TOKEN_REDIR
        || lexer->current_tok.type == TOKEN_OP)
        free(lexer->current_tok.value);
    lexer->current_tok = tmp;
    lexer->current_tok.type = tmp.type;
    if (lexer->current_tok.type == TOKEN_WORDS
        || lexer->current_tok.type == TOKEN_APO
        || lexer->current_tok.type == TOKEN_REDIR
        || lexer->current_tok.type == TOKEN_OP)
        lexer->current_tok.value = tmp.value;
    else
        lexer->current_tok.value = NULL;
    return tmp;
}
