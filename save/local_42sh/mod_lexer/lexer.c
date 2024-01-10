#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "lexer.h"
#include "token.h"
struct lexer *lexer_new(FILE *input)
{
    char *buf = malloc(256);
    size_t r = fread(buf,sizeof(char),256, input);
    if (r == 0)
        return NULL;
    struct lexer *new = malloc(sizeof(struct lexer));
    if (!new)
        return NULL;
    buf[r] = '\0';
    new->input = malloc(256);
    strcpy(new->input, buf);
    new->pos = 0;
    return new;
}

void lexer_free(struct lexer *lexer)
{
    free(lexer);
    lexer = NULL;
}

void skip_space(struct lexer *lexer)
{
    while (lexer->input[lexer->pos] == ' ')
        lexer->pos++;
}

int chara(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
        return 1;
    return 0;
}

struct token parse_input_for_tok(struct lexer *lexer)
{
    skip_space(lexer);
    struct token token;
    if (lexer->pos > strlen(lexer->input))
    {
        token.type = TOKEN_ERROR;
        perror("taille de l'input depasse");
        return token;
    }
    if (memcmp(lexer->input, "if", 2) == 0)
    {
        token.type = TOKEN_IF;
        lexer->pos += 2;
    }
    else if (memcmp(lexer->input, "then", 4) == 0)
    {
        token.type = TOKEN_THEN;
        lexer->pos += 4;
    }
    else if (memcmp(lexer->input, "elif", 4) == 0)
    {
        token.type = TOKEN_ELIF;
        lexer->pos += 4;
    }
    else if (memcmp(lexer->input, "ELSE", 4) == 0)
    {
        token.type = TOKEN_ELSE;
        lexer->pos += 4;
    }
    else if (memcmp(lexer->input, "fi", 2) == 0)
    {
        token.type = TOKEN_FI;
        lexer->pos += 2;
    }
    else if (memcmp(lexer->input, ";", 1) == 0)
    {
        token.type = TOKEN_PV;
        lexer->pos++;
    }
    else if (memcmp(lexer->input, "\n", 1) == 0)
    {
        token.type = TOKEN_BN;
        lexer->pos++;
    }
    else if (memcmp(lexer->input, "'", 1) == 0)
    {
        token.type = TOKEN_APO;
        lexer->pos++;
    }
    else if (chara(lexer->input[lexer->pos]) == 1)
    {
        int start_pos = lexer->pos;
        lexer->input++;
        int len = 1;
        while(chara(lexer->input[lexer->pos]) == 1)
        {
            lexer->input++;
            len++;
        }
        char *new = malloc(len + 1);
        new[len] = '\0';
        strncpy(new, &lexer->input[start_pos], len);
        token.type = TOKEN_WORDS;
        token.value = new;
        lexer->pos++;
    }
    else if (lexer->input[lexer->pos] == EOF)
    {
        token.type = TOKEN_EOF;
        lexer->pos++;
    }
    else
    {
        token.type = TOKEN_ERROR;
        perror("token not recognized");
    }
    return token;
}

struct token lexer_peek(struct lexer *lexer)
{
    struct token tmp = parse_input_for_tok(lexer);
    if (tmp.type != TOKEN_ERROR)
    {
        if (tmp.type == TOKEN_IF || tmp.type == TOKEN_FI)
            lexer->pos -= 2;
        if (tmp.type == TOKEN_THEN || tmp.type == TOKEN_ELIF || tmp.type == TOKEN_ELSE)
            lexer->pos -= 4;
        if (tmp.type == TOKEN_WORDS)
        {
            while (chara(lexer->input[lexer->pos - 1]) == 1)
                lexer->pos--;
        }
        else
            lexer->pos--;
    }
    return tmp;
}

struct token lexer_pop(struct lexer *lexer)
{
    struct token tmp = parse_input_for_tok(lexer);
    return tmp;
}

int main(void)
{
    FILE *f = fopen("file.txt", "r");
    struct lexer *lexer = lexer_new(f);
    struct token token = parse_input_for_tok(lexer);
    printf("%s\n%d\n%s\n", lexer->input, token.type, token.value);
}
