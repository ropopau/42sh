#ifndef TOKEN_H
#define TOKEN_H

#include <unistd.h>

enum token_type
{

    TOKEN_BN = 0, // '\n' JSP
    TOKEN_WORDS, // words OK
    TOKEN_EOF, // end of file OK
    TOKEN_ERROR, // it is not a real token, it is returned in case of invalid
    TOKEN_REDIR, // redirections '<'
    TOKEN_OP, // and/or
    TOKEN_EMPTY, // OK
    TOKEN_PIPE, // pipelines '|'
    TOKEN_NEGA, // negations '!'
    TOKEN_PV, // ';'
    TOKEN_ASS_WORDS, // assignment
    TOKEN_IF, // if
    TOKEN_THEN, // then
    TOKEN_ELIF, // elif
    TOKEN_ELSE, // else
    TOKEN_FI, // fi
    TOKEN_WHILE, // while/until
    TOKEN_UNTIL,
    TOKEN_DO, // do
    TOKEN_DONE, // done
    TOKEN_FOR, // for
    TOKEN_ACC_O, // {
    TOKEN_ACC_F, // }
    TOKEN_PAR_O, // (
    TOKEN_PAR_F // )

};

struct token
{
    enum token_type type; // The kind of token
    char *value; // If the token is a number, its value
};
#endif /* !TOKEN_H */
