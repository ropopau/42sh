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

static void addfront_free(struct lexer *lexer, struct token toadd)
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
static struct token new_tok(enum token_type type, char *value)
{
    struct token token;
    token.type = type;
    token.value = value;
    return token;
}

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
// Ajoute tout les element jusqu'a la fin de lexpansion
static int endofexp(struct lexer *lexer)
{
    if (lexer->current_tok.type == TOKEN_EMPTY)
    {
        char *val = calloc(10001, 1);
        lexer->current_tok = new_tok(TOKEN_WORDS, val);
        addfront_free(lexer, lexer->current_tok);
    }
    if (lexer->input[lexer->pos] == '{')
    {
        while (lexer->input[lexer->pos] != '}')
        {
            if (lexer->input[lexer->pos] != '\0'
                && lexer->input[lexer->pos] == ';'
                && isblank(lexer->input[lexer->pos]))
                return 0;
            lexer->current_tok.value[strlen(lexer->current_tok.value)] =
                lexer->input[lexer->pos];
            lexer->pos++;
        }
    }
    else
    {
        while (lexer->input[lexer->pos] != '\0'
               && lexer->input[lexer->pos] != '\n'
               && lexer->input[lexer->pos] != ';'
               && lexer->input[lexer->pos] != ' ')
        {
            lexer->current_tok.value[strlen(lexer->current_tok.value)] =
                lexer->input[lexer->pos];
            lexer->pos++;
        }
    }
    return 1;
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

/*
 *  Si quoted, et backslash, on ecrit
 *
 *
 *
 *
 *
 *
 */
static void quoting_stats(struct lexer *lexer, int is_quoted)
{
    char actu = lexer->input[lexer->pos];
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

// ========= FIN FONCTION ANNEXES =========

// Lis le prochain token et deplace le curseur apres
// Renvoie le token lu
// Nous avons suivie la SCL
struct token parse_input_for_tok(struct lexer *lexer)
{
    struct token tokerr = new_tok(TOKEN_ERROR, NULL);
    struct token end = new_tok(TOKEN_EOF, NULL);
    addfront_free(lexer, tokerr);
    int new_word = 1;
    while (1)
    {
        char actu = lexer->input[lexer->pos];
        if (new_word == 1)
        {
            lexer->current_tok = new_tok(TOKEN_EMPTY, NULL);
            new_word = 0;
        }
        if (lexer->temp_tok.type != TOKEN_EMPTY)
        {
            if (!if_temp_empty(lexer))
                return lexer->current_tok;
        }
        if (actu == '\0')
        {
            if (lexer->is_backslashed || lexer->is_quoted_simple
                || lexer->is_quoted_double)
            {
                lexer->is_backslashed = 0;
                lexer->is_quoted_simple = 0;
                lexer->is_quoted_double = 0;
                lexer->current_tok = tokerr;
                lexer->temp_tok = new_tok(TOKEN_EOF, NULL);
                return lexer->current_tok;
            }
            if (lexer->current_tok.type == TOKEN_EMPTY)
            {
                lexer->current_tok = end;
                return end;
            }
            is_spe(lexer);
            return lexer->current_tok;
        }

        if (!lexer->is_backslashed && !lexer->is_quoted_simple
            && !lexer->is_quoted_double)
        {
            if (lexer->current_tok.type == TOKEN_REDIR)
            {
                // Verifie si le token actuelle est tjrs probablement un
                // redir/operateur Sinon, on renvoie le token
                int v1 = verif_redir(lexer, lexer->current_tok.type, actu);
                if (v1 == 0)
                {
                    return lexer->current_tok;
                }
                continue;
            }

            if (actu == '<' || actu == '>')
            {
                if (lexer->current_tok.type == TOKEN_WORDS)
                {
                    // Si le mot precedent est juste un nombre
                    if (is_nb(lexer->current_tok.value))
                    {
                        lexer->current_tok.type = TOKEN_REDIR;
                        lexer->current_tok
                            .value[strlen(lexer->current_tok.value)] = actu;
                        lexer->pos++;
                        continue;
                    }
                }
                char *valred = calloc(10001, 1);
                valred[0] = actu;
                struct token newred = new_tok(TOKEN_REDIR, valred);
                addfront_free(lexer, newred);
                lexer->temp_tok = newred;
                lexer->pos++;
                // Sinon on le retourne et on commence un nouveau token
                if (lexer->current_tok.type == TOKEN_EMPTY)
                    continue;
                is_spe(lexer);
                return lexer->current_tok;
            }
            if (actu == '!')
            {
                enum token_type typesneg = TOKEN_NEGA;
                struct token neg = new_tok(typesneg, NULL);
                lexer->temp_tok = neg;
                if (lexer->current_tok.type == TOKEN_EMPTY)
                    continue;
                is_spe(lexer);
                return lexer->current_tok;
            }

            if (actu == '\n' || actu == ';')
            {
                enum token_type types = (actu == '\n') ? TOKEN_BN : TOKEN_PV;
                struct token bs = new_tok(types, NULL);
                lexer->temp_tok = bs;
                if (lexer->current_tok.type == TOKEN_EMPTY)
                    continue;
                is_spe(lexer);
                return lexer->current_tok;
            }
            if (lexer->current_tok.type == TOKEN_OP)
            {
                // Verifie si le token actuelle est tjrs probablement un
                // redir/operateur Sinon, on renvoie le token
                int v1 = verif_op(lexer, lexer->current_tok.type, actu);
                if (v1 == 0)
                {
                    return lexer->current_tok;
                }
                continue;
            }
            if (actu == '\\' || actu == '\'' || actu == '\"')
            {
                quoting_stats(lexer, 0);
                continue;
            }
            if (actu == '$')
            {
                if (endofexp(lexer))
                    continue;
                else
                    return tokerr;
            }
            int v2 = is_first_op(lexer, actu);
            if (v2 > 0)
            {
                if (lexer->current_tok.type == TOKEN_EMPTY)
                    continue;
                is_spe(lexer);
                return lexer->current_tok;
            }
            if (isblank(actu))
            {
                skip_blank(lexer);
                if (lexer->current_tok.type == TOKEN_EMPTY)
                    continue;
                is_spe(lexer);
                return lexer->current_tok;
            }
        }
        if (lexer->is_backslashed)
        {
            lexer->is_backslashed = 0;
            lexer->current_tok.value[strlen(lexer->current_tok.value)] = actu;
            lexer->pos++;
            continue;
        }
        if (actu == '\'' || actu == '\"' || actu == '\\')
        {
            quoting_stats(lexer, 1);
            continue;
        }

        if (lexer->current_tok.type == TOKEN_WORDS)
        {
            lexer->current_tok.value[strlen(lexer->current_tok.value)] = actu;
            lexer->pos++;
            continue;
        }

        if (actu == '#')
        {
            skip_comment(lexer);
            if (lexer->current_tok.type == TOKEN_EMPTY)
                continue;
            is_spe(lexer);
            return lexer->current_tok;
        }
        char *val = calloc(10001, 1);
        val[0] = lexer->input[lexer->pos];
        struct token new2 = new_tok(TOKEN_WORDS, val);
        addfront_free(lexer, new2);
        lexer->current_tok = new2;
        lexer->pos++;
    }
}

// recupere seulement le jeton sans avancer dans le input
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
