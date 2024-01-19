#include "lexer.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "token.h"

static int is_quoted_simple = 0;
static int is_quoted_double = 0;
static int is_backslashed = 0;

struct free_list{
    struct token actu;
    struct free_list *next;
};

static struct free_list *free_list;



static void addfront_free(struct token toadd){
    struct free_list *new = malloc(sizeof(struct free_list));
    new->actu = toadd;
    new->next = free_list;
    free_list = new;
}

static void free_free(struct free_list *a){
    if (a == NULL){
        return;
    }
    free_free(a->next);
    
    if (a->actu.value != NULL)
        free(a->actu.value);
    
    free(a);
    return;
}


struct lexer *lexer_new(FILE *input)
{
    char *buf = calloc(10001, 1);
    size_t r = fread(buf, sizeof(char), 10001, input);
    if (r == 0)
        return NULL;
    struct lexer *new = malloc(sizeof(struct lexer));
    if (!new)
        return NULL;
    struct token token;
    token.type = TOKEN_EMPTY;
    token.value = NULL;
    
    free_list = malloc(sizeof(struct free_list));
    free_list->actu = token;
    free_list->next = NULL;

    new->current_tok = token;
    buf[r - 1] = '\0';
    new->input = buf;
    new->pos = 0;

    return new;
}

void lexer_free(struct lexer *lexer)
{
    free_free(free_list);
    free(lexer->input);
    free(lexer);
}

static struct token new_tok(enum token_type type, char *value){
    struct token token;
    token.type = type;
    token.value = value;
    return token;
}

static int verif_opredr(struct lexer *lexer, enum token_type tok, char actu){

    struct token curr = lexer->current_tok;
    char temp[16];
    for (int i = 0; i < 16; i++){
        temp[i] = '\0';
    }

    strcpy(temp, curr.value);
    int taille = strlen(curr.value);
    temp[taille] = actu;
    
    if (tok == TOKEN_OP ){
        if (strcmp(temp, "&&") == 0 ||
                strcmp(temp, "||") == 0 ||
                strcmp(temp, "|") == 0 ||
                strcmp(temp, "!") == 0 ||
                strcmp(temp, "&") == 0){
            curr.value[taille] = actu;
            lexer->pos++;
            return 1;
        }
    }
    
    if (tok == TOKEN_REDIR){
        if (strcmp(temp, ">") == 0 ||
                strcmp(temp, "<") == 0 ||
                strcmp(temp, ">>") == 0 ||
                strcmp(temp, ">|") == 0 ||
                strcmp(temp, "<&") == 0 ||
                strcmp(temp, "<>") == 0 ||
                strcmp(temp, ">&") == 0 ){
            curr.value[taille] = actu;
            lexer->pos++;
            return 2;
        }
    }
    return 0;
}


static int endofexp(struct lexer *lexer){ 
    if (lexer->current_tok.type == TOKEN_EMPTY){
        char *val = calloc(10001, 1);
        lexer->current_tok = new_tok(TOKEN_WORDS, val);
        addfront_free(lexer->current_tok);
    }
    if (lexer->input[lexer->pos] == '{'){
        while (lexer->input[lexer->pos] != '}'){
            if (lexer->input[lexer->pos] != '\0' &&
                    lexer->input[lexer->pos] == ';' &&
                    isblank(lexer->input[lexer->pos]))
                return 0;
            lexer->current_tok.value[strlen(lexer->current_tok.value)] = lexer->input[lexer->pos];
            lexer->pos++;
        }
    }
    else{
        while (lexer->input[lexer->pos] != '\0' &&
                lexer->input[lexer->pos] != '\n' &&
                lexer->input[lexer->pos] != ';' &&
                lexer->input[lexer->pos] != ' '){
            lexer->current_tok.value[strlen(lexer->current_tok.value)] = lexer->input[lexer->pos];
            lexer->pos++;
        }
    }
    return 1;
}

static int is_first_opredir(char actu){
    if (actu == '|' || actu == '&' || actu == '!')
        return 1;
    if (actu == '>' || actu == '<')
        return 2;
    return 0;

}


static void skip_blank(struct lexer *lexer){
    while (isblank(lexer->input[lexer->pos])){
        lexer->pos++;
    }
}

static void skip_comment(struct lexer *lexer){
    while (lexer->input[lexer->pos] != '\n'){
        lexer->pos++;
    }
}

static struct token is_spe(struct token token){
    
    if (token.type != TOKEN_WORDS || token.value == NULL)
        return token;
    if (strcmp(token.value, "if") == 0)
        return new_tok(TOKEN_IF, NULL);
    else if (strcmp(token.value, "then") == 0)
        return new_tok(TOKEN_THEN, NULL);
    else if (strcmp(token.value, "elif") == 0)
        return new_tok(TOKEN_ELIF, NULL);
    else if (strcmp(token.value, "else") == 0)
        return new_tok(TOKEN_ELSE, NULL);
    else if (strcmp(token.value, "fi") == 0)
        return new_tok(TOKEN_FI, NULL);
    else if (strcmp(token.value, "while") == 0)
        return new_tok(TOKEN_WHILE, NULL);
    else if (strcmp(token.value, "until") == 0)
        return new_tok(TOKEN_UNTIL, NULL);
    else if (strcmp(token.value, "do") == 0)
        return new_tok(TOKEN_DO, NULL);
    else if (strcmp(token.value, "done") == 0)
        return new_tok(TOKEN_DONE, NULL);
    else if (strcmp(token.value, "for") == 0)
        return new_tok(TOKEN_FOR, NULL);
    return token;
}

// Lis le prochain token et deplace le curseur apres
// Renvoie le token lu
struct token parse_input_for_tok(struct lexer *lexer)
{
    struct token tokerr = new_tok(TOKEN_ERROR, NULL);
    addfront_free(tokerr);
    while (1){
        char actu = lexer->input[lexer->pos];
        struct token curr = lexer->current_tok;
        int is_quoted = (is_backslashed == 1) || (is_quoted_simple == 1) || (is_quoted_double == 1);
        if (actu == '\0'){
            if (is_quoted)
                return tokerr;
            struct token end = new_tok(TOKEN_EOF, NULL);
            if (curr.type == TOKEN_EMPTY)
                return end;
            lexer->current_tok = end;
            curr = is_spe(curr);
            return curr;
        }
        if (curr.type == TOKEN_PV || curr.type == TOKEN_BN){
            lexer->pos++;
            lexer->current_tok = new_tok(TOKEN_EMPTY, NULL);
            skip_blank(lexer);
            return curr;
        }

        if (!is_quoted)
        {
            if (actu == '\n'){ 
                struct token bs = new_tok(TOKEN_BN, NULL);
                lexer->current_tok = bs;
                if (curr.type == TOKEN_EMPTY)
                    continue;
                curr = is_spe(curr);
                return curr;
            }
            if (actu == ';'){
                struct token pv = new_tok(TOKEN_PV, NULL);
                lexer->current_tok = pv;
                if (curr.type == TOKEN_EMPTY)
                    continue;
                curr = is_spe(curr);
                return curr;
            }
            if (curr.type == TOKEN_OP || curr.type == TOKEN_REDIR){
                // Verifier si le mot actuelle combine avec le caractere actuel
                // fait un operateur / redirection
                // La position du lexer doit etre situe sur le prochain caractere
                // a lire
                // Si> 0, on ecrit dans le token actuel le caractere actuel
                int v1 = verif_opredr(lexer, curr.type, actu);
                if (v1 == 0){
                    if (strcmp(curr.value, "|") == 0 ||
                            strcmp(curr.value, "!") == 0){
                        curr.type = (curr.value[0] == '!') ? TOKEN_NEGA : TOKEN_PIPE;
                        curr.value = NULL;
                    }
                    lexer->current_tok = new_tok(TOKEN_EMPTY, NULL);
                    return curr;
                }
                continue;
            }

            if (actu == '\\' || actu == '\'' || actu == '\"'){
                if (actu == '\\'){
                    is_backslashed = 1;
                }
                else if (actu == '\''){
                    is_quoted_simple = 1;
                }
                else if (actu == '\"'){
                    is_quoted_double = 1;
                }
                if (curr.type == TOKEN_EMPTY)
                {
                    char *valempt = calloc(10001, 1);
                    lexer->current_tok = new_tok(TOKEN_WORDS, valempt);
                    addfront_free(lexer->current_tok);
                }
                lexer->current_tok.value[strlen(lexer->current_tok.value)] = actu;
                lexer->pos++;
                continue;
            }

            if (actu == '$'){
                // Avance le lexer jusqu'a la fin de l'expansion et return 1
                // renvoie 0 si erreur.
                if (endofexp(lexer))
                    continue;
                else
                    return tokerr;
            }
            
            // Verifie si le caractere actuelle est le debut d'un operateur ou
            // redirection. renvoie 1 si operateur, 2 si redirection
            // si oui, on renvoie le token actuel et on creer un nouveau token
            // avec comme debut le caractere actuel
            int v2 = is_first_opredir(actu);
            if (v2 > 0){
                int typez = (v2 == 1) ? TOKEN_OP : TOKEN_REDIR;
                char *opredirval = calloc(10001, 1);
                opredirval[0] = actu;
                struct token opredir = new_tok(typez, opredirval);
                addfront_free(opredir);
                lexer->current_tok = opredir;
                lexer->pos++;
                if (curr.type == TOKEN_EMPTY)
                    continue;
                curr = is_spe(curr);
                return curr;
            }
            
            if (isblank(actu)){
                skip_blank(lexer);
                if (curr.type == TOKEN_EMPTY)
                    continue;
                lexer->current_tok = new_tok(TOKEN_EMPTY, NULL);
                curr = is_spe(curr);
                return curr;
            }
        }
        if (actu == '\\' || actu == '\'' || actu == '\"'){
            if (actu == '\\'){
                is_backslashed = 0;
            }
            else if (actu == '\''){
                is_quoted_simple = 0;
            }
            else if (actu == '\"'){
                is_quoted_double = 0;
            }
            curr.value[strlen(curr.value)] = actu;
            lexer->pos++;
            continue;
        }

        if (curr.type == TOKEN_WORDS){
            curr.value[strlen(curr.value)] = actu;
            lexer->pos++;
            continue;
        }

        if (actu == '#'){
            skip_comment(lexer);
            lexer->current_tok = new_tok(TOKEN_EMPTY, NULL);
            if (curr.type == TOKEN_EMPTY)
                continue;
            curr = is_spe(curr);
            return curr;
        }
        
        char *val = calloc(10001, 1);
        val[0] = actu;
        struct token new_word = new_tok(TOKEN_WORDS, val);
        addfront_free(new_word);
        lexer->current_tok = new_word;
        lexer->pos++;
    }
}


// recupere seulement le jeton sans avancer dans le input
struct token lexer_peek(struct lexer *lexer)
{
    char *temp_input = lexer->input;
    int temp_pos = lexer->pos;
    struct token temptok = lexer->current_tok;
    
    struct token tmp = parse_input_for_tok(lexer);
    
    lexer->pos = temp_pos;
    lexer->input = temp_input;
    lexer->current_tok = temptok;
    return tmp;
}


// Deplace le curseur et met a jour le token
struct token lexer_pop(struct lexer *lexer)
{   
    if (lexer->current_tok.type == TOKEN_EOF){
        return lexer->current_tok;
    }
    struct token tmp = parse_input_for_tok(lexer);
    return tmp;
}
