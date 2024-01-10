#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "lexer.h"
#include "token.h"
struct lexer *lexer_new(FILE *input)
{
    char *buf = malloc(128);
    size_t r = fread(buf, sizeof(char), 128, input);
    if (r == 0)
        return NULL;
    struct lexer *new = malloc(sizeof(struct lexer));
    if (!new)
        return NULL;
    buf[r-1] = '\0';
    new->input = malloc(128);
    strcpy(new->input, buf);
    new->pos = 0;
    free(buf);
    return new;
}

void lexer_free(struct lexer *lexer)
{
    free(lexer->input);
    free(lexer);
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
    if (lexer->pos > strlen(lexer->input) + 1)
    {
        token.type = TOKEN_ERROR;
        perror("taille de l'input depasse");
        return token;
    }
    if (strncmp(&lexer->input[lexer->pos], "if", 2) == 0)
    {
        token.type = TOKEN_IF;
        lexer->pos += 2;
    }
    else if (strncmp(&lexer->input[lexer->pos], "then", 4) == 0)
    {
        token.type = TOKEN_THEN;
        lexer->pos += 4;
    }
    else if (strncmp(&lexer->input[lexer->pos], "elif", 4) == 0)
    {
        token.type = TOKEN_ELIF;
        lexer->pos += 4;
    }
    else if (strncmp(&lexer->input[lexer->pos], "else", 4) == 0)
    {
        token.type = TOKEN_ELSE;
        lexer->pos += 4;
    }
    else if (strncmp(&lexer->input[lexer->pos], "fi", 2) == 0)
    {
        token.type = TOKEN_FI;
        lexer->pos += 2;
    }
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
    else if (strncmp(&lexer->input[lexer->pos], "'", 1) == 0)
    {
        token.type = TOKEN_APO;
        lexer->pos++;
    }
    else if (chara(lexer->input[lexer->pos]) == 1)
    {
        int start_pos = lexer->pos;
        lexer->pos++;
        int len = 1;
        while(chara(lexer->input[lexer->pos]) == 1)
        {
            lexer->pos++;
            len++;
        }
        char *new = malloc(len + 1);
        new[len] = '\0';
        strncpy(new, &lexer->input[start_pos], len);
        token.type = TOKEN_WORDS;
        token.value = new;
        lexer->pos++;
    }
    else if (lexer->input[lexer->pos] == '\0')
    {
        token.type = TOKEN_EOF;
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
    printf("%d\n", tmp.type);
    if (tmp.type != TOKEN_ERROR && tmp.type != TOKEN_EOF) 
    {
        if (tmp.type == TOKEN_IF || tmp.type == TOKEN_FI)
        {
            while (lexer->input[lexer->pos - 1] == ' ')
                lexer->pos--;
            lexer->pos -= 2;
        }
        if (tmp.type == TOKEN_THEN || tmp.type == TOKEN_ELIF || tmp.type == TOKEN_ELSE)
        {
            while (lexer->input[lexer->pos - 1] == ' ')
                lexer->pos--;
            lexer->pos -= 4;
        }
        else if (tmp.type == TOKEN_WORDS)
        {
            while (lexer->input[lexer->pos - 1] == ' ')
                lexer->pos--;
            while (chara(lexer->input[lexer->pos - 1]))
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
    if (tmp.type != TOKEN_WORDS)
        tmp.value = 0;
    return tmp;
}

int main(void)
{
    FILE *f = fopen("file.txt", "r");
    struct lexer *lexer = lexer_new(f);
    struct token tok = parse_input_for_tok(lexer);
    printf("lex %s of pos %zu tok %d of value %s\n",lexer->input,lexer->pos,tok.type,tok.value);
    struct token token = lexer_peek(lexer); 
    printf("Peek 1\nlex %s of pos %zu tok %d of value %s\n",lexer->input,lexer->pos,token.type,token.value);
    struct token token2 = lexer_peek(lexer);
    printf("Peek 2\nlex %s of pos %zu tok %d of value %s\n",lexer->input,lexer->pos,token2.type,token2.value);
    lexer_free(lexer);
}
