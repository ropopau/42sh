#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"

static int endofexp_bracket(struct lexer *lexer, char end);
static int endofexp(struct lexer *lexer);

// Verifie si la concatenation du mot actuel et le nouveau caractere forme aussi
// un operateur/redirection
static int verif_op(struct lexer *lexer, enum token_type tok, char actu)
{
    char *cpy = calloc(128, sizeof(char));
    char *temp = cpy;
    strcpy(temp, lexer->current_tok.value);
    int taille = strlen(lexer->current_tok.value);
    temp[taille] = actu;
    if (tok == TOKEN_OP)
    {
        if (strcmp(temp, "&&") == 0 || strcmp(temp, "||") == 0
            || strcmp(temp, "|") == 0 || strcmp(temp, "&") == 0)
        {
            free(cpy);
            lexer->current_tok.value[taille] = actu;
            lexer->pos++;
            return 1;
        }
    }
    free(cpy);
    if (strcmp(lexer->current_tok.value, "|") == 0)
    {
        lexer->current_tok.type = TOKEN_PIPE;
        lexer->current_tok.value = NULL;
    }
    return 0;
}

static int verif_redir(struct lexer *lexer, enum token_type tok, char actu)
{
    char *cpy = calloc(128, sizeof(char));
    char *temp = cpy;
    strcpy(temp, lexer->current_tok.value);
    int taille = strlen(lexer->current_tok.value);
    temp[taille] = actu;
    if (tok == TOKEN_REDIR)
    {
        while ((*temp >= '0' && *temp <= '9') || (*temp >= 'a' && *temp <= 'z')
               || (*temp >= 'A' && *temp <= 'Z'))
        {
            temp++;
        }

        if (lexer->input[lexer->pos] == '\0' || isblank(*temp))
        {
            free(cpy);
            // lexer->current_tok.value[taille] = actu;
            lexer->current_tok.type = TOKEN_WORDS;
            lexer->pos++;
            return 0;
        }

        if (*temp == '\0')
        {
            free(cpy);
            lexer->current_tok.value[taille] = actu;
            lexer->pos++;
            return 2;
        }
        if (strcmp(temp, ">") == 0 || strcmp(temp, "<") == 0
            || strcmp(temp, ">>") == 0 || strcmp(temp, ">|") == 0
            || strcmp(temp, "<&") == 0 || strcmp(temp, "<>") == 0
            || strcmp(temp, ">&") == 0)
        {
            free(cpy);
            lexer->current_tok.value[taille] = actu;
            lexer->pos++;
            return 2;
        }
    }
    free(cpy);
    return 0;
}

static int endofexp_bracket(struct lexer *lexer, char end)
{
    lexer->current_tok.value[strlen(lexer->current_tok.value)] =
        lexer->input[lexer->pos];
    lexer->pos++;
    while (lexer->input[lexer->pos] != end)
    {
        if (lexer->input[lexer->pos] == '\\')
        {
            lexer->current_tok.value[strlen(lexer->current_tok.value)] =
                lexer->input[lexer->pos];
            lexer->current_tok.value[strlen(lexer->current_tok.value)] =
                lexer->input[lexer->pos + 1];
            lexer->pos += 2;
            continue;
        }
        if (lexer->input[lexer->pos] == '$')
        {
            if (!endofexp(lexer))
                return 0;
        }
        if (end == ')')
        {
            if (lexer->input[lexer->pos] == '\0')
                return 1;
        }
        else
        {
            if (lexer->input[lexer->pos] == '\0'
                || lexer->input[lexer->pos] == ';')
                return 0;
        }

        lexer->current_tok.value[strlen(lexer->current_tok.value)] =
            lexer->input[lexer->pos];
        lexer->pos++;
    }

    lexer->current_tok.value[strlen(lexer->current_tok.value)] =
        lexer->input[lexer->pos];
    lexer->pos++;

    return 1;
}

// Ajoute tout les element jusqu'a la fin de lexpansion
static int endofexp(struct lexer *lexer)
{
    if (lexer->current_tok.type == TOKEN_EMPTY)
    {
        char *val = calloc(10001, 1);
        lexer->current_tok = new_tok(TOKEN_WORDS, val);
        addfront_free(lexer, lexer->current_tok);
    }
    if (lexer->input[lexer->pos] != '`')
    {
        lexer->current_tok.value[strlen(lexer->current_tok.value)] =
            lexer->input[lexer->pos];
        lexer->pos++;
    }
    int res = 1;
    if (lexer->input[lexer->pos] == '{')
        res = endofexp_bracket(lexer, '}');
    else if (lexer->input[lexer->pos] == '(')
        res = endofexp_bracket(lexer, ')');
    else if (lexer->input[lexer->pos] == '`')
        res = endofexp_bracket(lexer, '`');
    else
    {
        while (lexer->input[lexer->pos] != '\0'
               && lexer->input[lexer->pos] != '\n'
               && lexer->input[lexer->pos] != ';'
               && lexer->input[lexer->pos] != ')'
               && lexer->input[lexer->pos] != '('
               && lexer->input[lexer->pos] != ' ')
        {
            lexer->current_tok.value[strlen(lexer->current_tok.value)] =
                lexer->input[lexer->pos];
            lexer->pos++;
        }
    }
    return res;
}

/* Nous avons choisis de recuperer uniquement des token words, et verifier
 * uniquement avant de le renvoyer si celui ci etait un token specifique Cela
 * rend le code plus clair et comprehensible
 */
static void is_spe(struct lexer *lexer)
{
    if (lexer->current_tok.type != TOKEN_WORDS
        || lexer->current_tok.value == NULL)
    {
        return;
    }
    if (strcmp(lexer->current_tok.value, "if") == 0)
        lexer->current_tok.type = TOKEN_IF;
    else if (strcmp(lexer->current_tok.value, "then") == 0)
        lexer->current_tok.type = TOKEN_THEN;
    else if (strcmp(lexer->current_tok.value, "elif") == 0)
        lexer->current_tok.type = TOKEN_ELIF;
    else if (strcmp(lexer->current_tok.value, "else") == 0)
        lexer->current_tok.type = TOKEN_ELSE;
    else if (strcmp(lexer->current_tok.value, "fi") == 0)
        lexer->current_tok.type = TOKEN_FI;
    else if (strcmp(lexer->current_tok.value, "while") == 0)
        lexer->current_tok.type = TOKEN_WHILE;
    else if (strcmp(lexer->current_tok.value, "until") == 0)
        lexer->current_tok.type = TOKEN_UNTIL;
    else if (strcmp(lexer->current_tok.value, "do") == 0)
        lexer->current_tok.type = TOKEN_DO;
    else if (strcmp(lexer->current_tok.value, "done") == 0)
        lexer->current_tok.type = TOKEN_DONE;
    else if (strcmp(lexer->current_tok.value, "for") == 0)
        lexer->current_tok.type = TOKEN_FOR;
    else if (strcmp(lexer->current_tok.value, "!") == 0)
        lexer->current_tok.type = TOKEN_NEGA;
    else if (strcmp(lexer->current_tok.value, "{") == 0)
        lexer->current_tok.type = TOKEN_ACC_O;
    else if (strcmp(lexer->current_tok.value, "}") == 0)
        lexer->current_tok.type = TOKEN_ACC_F;
}
// ========= DEBUT DES FONCTIONS ANNEXES ==========
static int is_first_op(struct lexer *lexer, char actu)
{
    int ret = 0;
    if (actu == '|' || actu == '&')
        ret = 1;
    if (ret != 0)
    {
        int typez = TOKEN_OP;
        char *opval = calloc(10001, 1);
        opval[0] = actu;
        struct token op = new_tok(typez, opval);
        addfront_free(lexer, op);
        lexer->temp_tok = op;
        lexer->pos++;
    }
    return ret;
}

// Ignore les espaces vides
static void skip_blank(struct lexer *lexer)
{
    while (isblank(lexer->input[lexer->pos]))
    {
        lexer->pos++;
    }
}

// Ignore les commentaires
static void skip_comment(struct lexer *lexer)
{
    while (lexer->input[lexer->pos] != '\0' && lexer->input[lexer->pos] != '\n')
    {
        lexer->pos++;
    }
}

static int if_temp_empty(struct lexer *lexer)
{
    if (lexer->temp_tok.type == TOKEN_OP || lexer->temp_tok.type == TOKEN_REDIR)
    {
        lexer->current_tok = lexer->temp_tok;
        lexer->temp_tok = new_tok(TOKEN_EMPTY, NULL);
        return 1;
    }
    else
    {
        lexer->pos++;
        skip_blank(lexer);
        lexer->current_tok = lexer->temp_tok;
        lexer->temp_tok = new_tok(TOKEN_EMPTY, NULL);
        return 0;
    }
}

static int is_nb(char *str)
{
    char *temp = str;
    while (*temp != '\0')
    {
        if (*temp < '0' || *temp > '9')
            return 0;
        temp++;
    }
    return 1;
}

int set_start(struct lexer *lexer, int *new_word)
{
    char actu = lexer->input[lexer->pos];
    if (*new_word == 1)
    {
        lexer->current_tok = new_tok(TOKEN_EMPTY, NULL);
        *new_word = 0;
    }
    if (lexer->temp_tok.type != TOKEN_EMPTY)
    {
        if (!if_temp_empty(lexer))
            return 1;
    }
    if (actu == '\0')
    {
        if (lexer->is_backslashed || lexer->is_quoted_simple
            || lexer->is_quoted_double)
        {
            lexer->is_backslashed = 0;
            lexer->is_quoted_simple = 0;
            lexer->is_quoted_double = 0;
            lexer->current_tok = new_tok(TOKEN_ERROR, NULL);
            lexer->temp_tok = new_tok(TOKEN_EOF, NULL);
            return 1;
        }
        if (lexer->current_tok.type == TOKEN_EMPTY)
        {
            lexer->current_tok = new_tok(TOKEN_EOF, NULL);
            return 1;
        }
        is_spe(lexer);
        return 1;
    }
    return 0;
}

int set_redir(struct lexer *lexer)
{
    char actu = lexer->input[lexer->pos];
    if (lexer->current_tok.type == TOKEN_REDIR)
    {
        int v1 = verif_redir(lexer, lexer->current_tok.type, actu);
        if (v1 == 0)
            return 1;
        return 2;
    }
    if (actu == '<' || actu == '>')
    {
        if (lexer->current_tok.type == TOKEN_WORDS)
        {
            if (is_nb(lexer->current_tok.value))
            {
                lexer->current_tok.type = TOKEN_REDIR;
                lexer->current_tok.value[strlen(lexer->current_tok.value)] =
                    actu;
                lexer->pos++;
                return 2;
            }
        }
        char *valred = calloc(10001, 1);
        valred[0] = actu;
        struct token newred = new_tok(TOKEN_REDIR, valred);
        addfront_free(lexer, newred);
        lexer->temp_tok = newred;
        lexer->pos++;
        if (lexer->current_tok.type == TOKEN_EMPTY)
            return 2;
        is_spe(lexer);
        return 1;
    }
    return 0;
}

int set_oper(struct lexer *lexer)
{
    char actu = lexer->input[lexer->pos];
    if (lexer->current_tok.type == TOKEN_OP)
    {
        int v1 = verif_op(lexer, lexer->current_tok.type, actu);
        if (v1 == 0)
            return 1;
        return 2;
    }
    int v2 = is_first_op(lexer, actu);
    if (v2 > 0)
    {
        if (lexer->current_tok.type == TOKEN_EMPTY)
            return 2;
        is_spe(lexer);
        return 1;
    }
    return 0;
}

int set_stats(struct lexer *lexer)
{
    char actu = lexer->input[lexer->pos];
    int is_quoted = lexer->is_backslashed || lexer->is_quoted_simple
        || lexer->is_quoted_double;
    if (actu == '\\' || actu == '\'' || actu == '\"')
    {
        if (is_quoted)
        {
            if (actu == '\\')
                lexer->is_backslashed = 1;
            else if (actu == '\'')
                lexer->is_quoted_simple = 0;
            else if (actu == '\"')
                lexer->is_quoted_double = 0;
        }
        else
        {
            if (actu == '\\')
                lexer->is_backslashed = 1;
            else if (actu == '\'')
                lexer->is_quoted_simple = 1;
            else if (actu == '\"')
                lexer->is_quoted_double = 1;

            if (lexer->current_tok.type == TOKEN_EMPTY)
            {
                char *valempt = calloc(10001, 1);
                lexer->current_tok = new_tok(TOKEN_WORDS, valempt);
                addfront_free(lexer, lexer->current_tok);
            }
        }
        lexer->current_tok.value[strlen(lexer->current_tok.value)] = actu;
        lexer->pos++;
        return 2;
    }
    return 0;
}

int set_spe1(struct lexer *lexer)
{
    char actu = lexer->input[lexer->pos];
    if (actu == '\n' || actu == ';' || actu == '(' || actu == ')')
    {
        enum token_type types = (actu == '\n') ? TOKEN_BN : TOKEN_PV;
        if (actu == '(')
            types = TOKEN_PAR_O;
        if (actu == ')')
            types = TOKEN_PAR_F;

        struct token bs = new_tok(types, NULL);
        lexer->temp_tok = bs;
        if (lexer->current_tok.type == TOKEN_EMPTY)
            return 2;
        is_spe(lexer);
        return 1;
    }
    if (actu == '$' || actu == '`')
    {
        if (endofexp(lexer))
            return 2;
        else
        {
            lexer->current_tok = new_tok(TOKEN_ERROR, NULL);
            return 1;
        }
    }
    if (isblank(actu))
    {
        skip_blank(lexer);
        if (lexer->current_tok.type == TOKEN_EMPTY)
            return 2;
        is_spe(lexer);
        return 1;
    }
    return 0;
}

int set_spe2(struct lexer *lexer)
{
    char actu = lexer->input[lexer->pos];
    if (actu == '(' || actu == ')')
    {
        if (lexer->current_tok.type != TOKEN_EMPTY)
        {
            if (actu == ')')
            {
                char *par1 = calloc(128, 1);
                par1[0] = (actu == ')') ? ')' : '(';
                enum token_type t = (actu == ')') ? TOKEN_PAR_F : TOKEN_PAR_O;
                lexer->temp_tok = new_tok(t, par1);
                addfront_free(lexer, lexer->temp_tok);
                lexer->pos++;
                return 1;
            }
            else
            {
                lexer->current_tok = new_tok(TOKEN_ERROR, NULL);
                return 1;
            }
        }
        char *par1 = calloc(128, 1);
        par1[0] = (actu == ')') ? ')' : '(';
        enum token_type t = (actu == ')') ? TOKEN_PAR_F : TOKEN_PAR_O;
        lexer->current_tok = new_tok(t, par1);
        addfront_free(lexer, lexer->current_tok);
        lexer->pos++;
        return 1;
    }
    if (lexer->current_tok.type == TOKEN_WORDS)
    {
        lexer->current_tok.value[strlen(lexer->current_tok.value)] = actu;
        lexer->pos++;
        return 2;
    }
    if (actu == '#')
    {
        skip_comment(lexer);
        if (lexer->current_tok.type == TOKEN_EMPTY)
            return 2;
        is_spe(lexer);
        return 1;
    }

    return 0;
}

void set_new(struct lexer *lexer)
{
    char *val = calloc(10001, 1);
    val[0] = lexer->input[lexer->pos];
    struct token new2 = new_tok(TOKEN_WORDS, val);
    addfront_free(lexer, new2);
    lexer->current_tok = new2;
    lexer->pos++;
}
