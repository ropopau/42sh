#ifndef TOKEN_H
#define TOKEN_H

#include <unistd.h>

enum token_type
{
    TOKEN_IF, // if
    TOKEN_THEN, // then
    TOKEN_ELIF, // elif
    TOKEN_ELSE, // else
    TOKEN_FI, // fi
    TOKEN_PV, // ';'
    TOKEN_BN, // '\n'
    TOKEN_APO, // "'"
    TOKEN_WORDS, // words
    TOKEN_EOF, // end of file
    TOKEN_ERROR, // it is not a real token, it is returned in case of invalid
    TOKEN_REDIR, // redirections '<'
    TOKEN_PIPE, // pipelines '|'
    TOKEN_NEGA, // negations '!'
    TOKEN_WHILE, // while
    TOKEN_UNTIL, // until
    TOKEN_DO, // do
    TOKEN_DONE, // done
    TOKEN_OP, // and/or
    TOKEN_DOUBLE, // '"'
    TOKEN_ESC, // '\'
    TOKEN_VAR, // variables '$'
    TOKEN_FOR // for
};

struct token
{
    enum token_type type; // The kind of token
    char *value; // If the token is a number, its value
};
#endif /* !TOKEN_H */
