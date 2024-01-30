#include <criterion/criterion.h>
#include <stdio.h>
#include <stdlib.h>

#include "../src/lexer/lexer.h"

Test(lexer, lexer_new)
{
    char *text = "echo if else";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    size_t act = 0;
    size_t exp = lexer->pos;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    lexer_free(lexer);
}

Test(parse_input, simple_parse_input)
{
    char *text = "if then else";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 3;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_IF;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);

    lexer_free(lexer);
}
Test(parse_input, multiple_parse)
{
    char *text = "if then else";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);

    size_t act = 3;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_IF;
    size_t exp_type = token.type;

    struct token token2 = parse_input_for_tok(lexer);

    size_t act_2 = 8;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = TOKEN_THEN;
    size_t exp_type_2 = token2.type;

    struct token token3 = parse_input_for_tok(lexer);

    size_t act_3 = 12;
    size_t exp_3 = lexer->pos;

    size_t act_type_3 = TOKEN_ELSE;
    size_t exp_type_3 = token3.type;

    cr_expect_eq(act, exp, "Expected pos after 1st parse_input %zu. Got %zu.\n",
                 act, exp);
    cr_expect_eq(act_type, exp_type,
                 "Expected 1st parse type %zu. Got type %zu.\n", act_type,
                 exp_type);

    cr_expect_eq(act_2, exp_2,
                 "Expected pos after 2nd parse_input %zu. Got %zu.\n", act_2,
                 exp_2);
    cr_expect_eq(act_type_2, exp_type_2,
                 "Expected 2nd parse type %zu. Got type %zu.\n", act_type_2,
                 exp_type_2);

    cr_expect_eq(act_3, exp_3,
                 "Expected pos after 3rd parse_input %zu. Got %zu.\n", act_3,
                 exp_3);
    cr_expect_eq(act_type_3, exp_type_3,
                 "Expected 3rd parse type %zu. Got type %zu.\n", act_type_3,
                 exp_type_3);
    lexer_free(lexer);
}

Test(parse_input, pv_just_after_a_word)
{
    char *text = "toto; tata";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_WORDS;
    size_t exp_type = token.type;

    struct token token2 = parse_input_for_tok(lexer);
    size_t act_2 = 6;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = TOKEN_PV;
    size_t exp_type_2 = token2.type;

    cr_expect_eq(act, exp, "Expected pos after 1st parse_input %zu. Got %zu.\n",
                 act, exp);
    cr_expect_eq(act_type, exp_type,
                 "Expected 1st parse type %zu. Got type %zu.\n", act_type,
                 exp_type);

    cr_expect_eq(act_2, exp_2,
                 "Expected pos after 2nd parse_input %zu. Got %zu.\n", act_2,
                 exp_2);
    cr_expect_eq(act_type_2, exp_type_2,
                 "Expected 2nd parse type %zu. Got type %zu.\n", act_type_2,
                 exp_type_2);
    lexer_free(lexer);
}
Test(parse_input, parse_if)
{
    char *text = "if";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_IF;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_then)
{
    char *text = "then";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_THEN;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_elif)
{
    char *text = "elif";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_ELIF;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_else)
{
    char *text = "else";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_ELSE;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_fi)
{
    char *text = "fi";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_FI;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}
Test(parse_input, parse_pv)
{
    char *text = ";";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 1;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_PV;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_bn)
{
    char *text = "\n";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 1;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_BN;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_apo)
{
    char *text = "'";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 1;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_ERROR;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_words)
{
    char *text = "totoro";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 6;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_WORDS;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_eof)
{
    char *text = "";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 0;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_EOF;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_redir)
{
    char *text = ">";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 1;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_REDIR;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_redir_bis)
{
    char *text = ">|";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_REDIR;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(lexer_peek, first_peek)
{
    char *text = "echo";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_peek(lexer);
    size_t act = 0;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_WORDS;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(lexer_peek, peek_then)
{
    char *text = "then";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_peek(lexer);
    size_t act = 0;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_THEN;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(lexer_peek, peek_with_comments)
{
    char *text = "#this will not be read\ntoto";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_peek(lexer);
    size_t act = 0;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_BN;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(lexer_peek, peek_with_redir)
{
    char *text = ">| toto.txt";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_peek(lexer);
    size_t act = 0;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_REDIR;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(lexer_peek, peek_after_parse)
{
    char *text = "echo if";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 5;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_WORDS;
    size_t exp_type = token.type;

    struct token token2 = lexer_peek(lexer);
    size_t act_2 = 5;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = TOKEN_IF;
    size_t exp_type_2 = token2.type;
    cr_expect_eq(act, exp, "Expected at 1st parse pos %zu. Got %zu.\n", act,
                 exp);
    cr_expect_eq(act_type, exp_type,
                 "Expected at 1st parse type %zu. Got type %zu.\n", act_type,
                 exp_type);

    cr_expect_eq(act_2, exp_2, "Expected after peek pos %zu. Got %zu.\n", act_2,
                 exp_2);
    cr_expect_eq(act_type_2, exp_type_2,
                 "Expected after peek type %zu. Got type %zu.\n", act_type_2,
                 exp_type_2);
    lexer_free(lexer);
}

Test(lexer_peek, peek_multiple_times)
{
    char *text = "echo if";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 5;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_WORDS;
    size_t exp_type = token.type;

    struct token token2 = lexer_peek(lexer);
    size_t act_2 = 5;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = TOKEN_IF;
    size_t exp_type_2 = token2.type;

    struct token token3 = lexer_peek(lexer);
    size_t act_3 = 5;
    size_t exp_3 = lexer->pos;

    size_t act_type_3 = TOKEN_IF;
    size_t exp_type_3 = token3.type;

    struct token token4 = lexer_peek(lexer);
    size_t act_4 = 5;
    size_t exp_4 = lexer->pos;

    size_t act_type_4 = TOKEN_IF;
    size_t exp_type_4 = token4.type;
    cr_expect_eq(act, exp, "Expected at 1st parse pos %zu. Got %zu.\n", act,
                 exp);
    cr_expect_eq(act_type, exp_type,
                 "Expected at 1st parse type %zu. Got type %zu.\n", act_type,
                 exp_type);

    cr_expect_eq(act_2, exp_2, "Expected after peek pos %zu. Got %zu.\n", act_2,
                 exp_2);
    cr_expect_eq(act_type_2, exp_type_2,
                 "Expected after peek type %zu. Got type %zu.\n", act_type_2,
                 exp_type_2);

    cr_expect_eq(act_3, exp_3, "Expected 2nd peek pos %zu. Got %zu.\n", act_3,
                 exp_3);
    cr_expect_eq(act_type_3, exp_type_3,
                 "Expected 2nd peek type %zu. Got type %zu.\n", act_type_3,
                 exp_type_3);

    cr_expect_eq(act_4, exp_4, "Expected 4th peek pos %zu. Got %zu.\n", act_4,
                 exp_4);
    cr_expect_eq(act_type_4, exp_type_4,
                 "Expected after peek type %zu. Got type %zu.\n", act_type_4,
                 exp_type_4);
    lexer_free(lexer);
}

Test(lexer_pop, first_pop)
{
    char *text = "if toto";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_pop(lexer);
    size_t act = 3;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_IF;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);

    lexer_free(lexer);
}

Test(lexer_pop, pop_words)
{
    char *text = "echo toto";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 5;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_WORDS;
    size_t exp_type = token.type;

    struct token token2 = lexer_pop(lexer);
    size_t act_2 = 9;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = TOKEN_WORDS;
    size_t exp_type_2 = token2.type;
    cr_expect_eq(act, exp, "Expected at 1st parse pos %zu. Got %zu.\n", act,
                 exp);
    cr_expect_eq(act_type, exp_type,
                 "Expected at 1st parse type %zu. Got type %zu.\n", act_type,
                 exp_type);

    cr_expect_eq(act_2, exp_2, "Expected after pop pos %zu. Got %zu.\n", act_2,
                 exp_2);
    cr_expect_eq(act_type_2, exp_type_2,
                 "Expected after pop type %zu. Got type %zu.\n", act_type_2,
                 exp_type_2);
    lexer_free(lexer);
}

Test(lexer_peek, pop_with_comments)
{
    char *text = "#this will not be read\ntoto";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_pop(lexer);
    size_t act = 23;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_BN;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(lexer_pop, multiple_pop)
{
    char *text = "if then else";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_pop(lexer);
    size_t act = 3;
    size_t exp = lexer->pos;

    size_t act_type = TOKEN_IF;
    size_t exp_type = token.type;

    struct token token2 = lexer_pop(lexer);
    size_t act_2 = 8;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = TOKEN_THEN;
    size_t exp_type_2 = token2.type;

    struct token token3 = lexer_pop(lexer);
    size_t act_3 = 12;
    size_t exp_3 = lexer->pos;

    size_t act_type_3 = TOKEN_ELSE;
    size_t exp_type_3 = token3.type;

    cr_expect_eq(act, exp, "Expected at 1st pop pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type,
                 "Expected at 1st pop type %zu. Got type %zu.\n", act_type,
                 exp_type);

    cr_expect_eq(act_2, exp_2, "Expected at 2nd pop pos %zu. Got %zu.\n", act_2,
                 exp_2);
    cr_expect_eq(act_type_2, exp_type_2,
                 "Expected at 2nd pop type %zu. Got type %zu.\n", act_type_2,
                 exp_type_2);

    cr_expect_eq(act_3, exp_3, "Expected at 3rd pop pos %zu. Got %zu.\n", act_3,
                 exp_3);
    cr_expect_eq(act_type_3, exp_type_3,
                 "Expected at 3rd pop type %zu. Got type %zu.\n", act_type_3,
                 exp_type_3);
    lexer_free(lexer);
}

Test(parse_input, parse_pipe)
{
    char *text = "|command2";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 1;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_PIPE;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}
Test(parse_input, parse_negation)
{
    char *text = "!command1";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 1;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_NEGA;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_while)
{
    char *text = "while";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 5;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_WHILE;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}
Test(parse_input, parse_until)
{
    char *text = "until";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 5;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_UNTIL;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}
Test(parse_input, parse_do)
{
    char *text = "do";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_DO;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}
Test(parse_input, parse_done)
{
    char *text = "done";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_DONE;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}
Test(parse_input, parse_and)
{
    char *text = "&&";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_OP;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_or)
{
    char *text = "||";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_OP;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}
Test(parse_input, parse_double_quote)
{
    char *text = "\"";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 1;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_ERROR;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}
Test(parse_input, parse_escape)
{
    char *text = "\\";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 1;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_ERROR;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}
Test(parse_input, parse_variable)
{
    char *text = "$";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 1;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_WORDS;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_for)
{
    char *text = "for";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 3;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_FOR;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_redir1)
{
    char *text = "echo 1234>file.txt";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    struct token token2 = parse_input_for_tok(lexer);
    

    size_t act = 10;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_REDIR;
    size_t exp_type = token2.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_redir2)
{
    char *text = "echo 1234 >file.txt";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    struct token token2 = parse_input_for_tok(lexer);

    size_t act2 = 10;
    size_t exp2 = lexer->pos;
    size_t act_type2 = TOKEN_WORDS;
    size_t exp_type2 = token2.type;

    struct token token3 = parse_input_for_tok(lexer);

    size_t act3 = 11;
    size_t exp3 = lexer->pos;
    size_t act_type3 = TOKEN_REDIR;
    size_t exp_type3 = token3.type;

    cr_expect_eq(act2, exp2, "Expected pos %zu. Got %zu.\n", act2, exp2);
    cr_expect_eq(act_type2, exp_type2, "Expected type %zu. Got type %zu.\n",
                 act_type2, exp_type2);
    cr_expect_eq(act3, exp3, "Expected pos %zu. Got %zu.\n", act3, exp3);
    cr_expect_eq(act_type3, exp_type3, "Expected type %zu. Got type %zu.\n",
                 act_type3, exp_type3);
    lexer_free(lexer);
}

Test(parse_input, parse_redir3)
{
    char *text = "echo 1234>";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    struct token token2 = parse_input_for_tok(lexer);
    size_t act = 10;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_REDIR;
    size_t exp_type = token2.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}


Test(parse_input, parse_simple_nb)
{
    char *text = "echo 1234";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    struct token token2 = parse_input_for_tok(lexer);
    size_t act = 9;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_WORDS;
    size_t exp_type = token2.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_char_and_nb_after)
{
    char *text = "echo 1234qwer";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    struct token token2 = parse_input_for_tok(lexer);
    size_t act = 13;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_WORDS;
    size_t exp_type = token2.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_char_and_nb_before)
{
    char *text = "echo qwer1234";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    struct token token2 = parse_input_for_tok(lexer);
    size_t act = 13;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_WORDS;
    size_t exp_type = token2.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_char_and_nb_mid)
{
    char *text = "echo qw1234er";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    struct token token2 = parse_input_for_tok(lexer);
    size_t act = 13;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_WORDS;
    size_t exp_type = token2.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_redir5)
{
    char *text = "echo >1234";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    struct token token2 = parse_input_for_tok(lexer);
    size_t act = 6;
    size_t exp = lexer->pos;
    size_t act_type = TOKEN_REDIR;
    size_t exp_type = token2.type;

    struct token token3 = parse_input_for_tok(lexer);
    size_t act3 = 10;
    size_t exp3 = lexer->pos;
    size_t act_type3 = TOKEN_WORDS;
    size_t exp_type3 = token3.type;
    
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    cr_expect_eq(act3, exp3, "Expected pos %zu. Got %zu.\n", act3, exp3);
    cr_expect_eq(act_type3, exp_type3, "Expected type %zu. Got type %zu.\n",
                 act_type3, exp_type3);
    lexer_free(lexer);
}

Test(parse_input, acc_pas_ok)
{
    char *text = "{echo toto}";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token1 = parse_input_for_tok(lexer);
    
    size_t act1 = 6;
    size_t exp1 = lexer->pos;
    size_t act_type1 = TOKEN_WORDS;
    size_t exp_type1 = token1.type;
    
    struct token token2 = parse_input_for_tok(lexer);
    
    size_t act2 = 11;
    size_t exp2 = lexer->pos;
    size_t act_type2 = TOKEN_WORDS;
    size_t exp_type2 = token2.type;

    cr_expect_eq(act1, exp1, "Expected pos %zu. Got %zu.\n", act1, exp1);
    cr_expect_eq(act_type1, exp_type1, "Expected type %zu. Got type %zu.\n",
                 act_type1, exp_type1);
    cr_expect_eq(act2, exp2, "Expected pos %zu. Got %zu.\n", act2, exp2);
    cr_expect_eq(act_type2, exp_type2, "Expected type %zu. Got type %zu.\n",
                 act_type2, exp_type2);
    lexer_free(lexer);
}

Test(parse_input, acc_ok)
{
    char *text = "{ echo toto }";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token1 = parse_input_for_tok(lexer);
    
    size_t act1 = 2;
    size_t exp1 = lexer->pos;
    size_t act_type1 = TOKEN_ACC_O;
    size_t exp_type1 = token1.type;
    
    struct token token2 = parse_input_for_tok(lexer);
    
    size_t act2 = 7;
    size_t exp2 = lexer->pos;
    size_t act_type2 = TOKEN_WORDS;
    size_t exp_type2 = token2.type;

    cr_expect_eq(act1, exp1, "Expected pos %zu. Got %zu.\n", act1, exp1);
    cr_expect_eq(act_type1, exp_type1, "Expected type %zu. Got type %zu.\n",
                 act_type1, exp_type1);
    cr_expect_eq(act2, exp2, "Expected pos %zu. Got %zu.\n", act2, exp2);
    cr_expect_eq(act_type2, exp_type2, "Expected type %zu. Got type %zu.\n",
                 act_type2, exp_type2);
    lexer_free(lexer);
}
Test(parse_input, parent1)
{
    char *text = "(qwe) qwer()";
    FILE *file = fmemopen(text, strlen(text) + 1, "r");
    struct lexer *lexer = lexer_new(file);
    struct token token1 = parse_input_for_tok(lexer);
    
    size_t act1 = 1;
    size_t exp1 = lexer->pos;
    size_t act_type1 = TOKEN_PAR_O;
    size_t exp_type1 = token1.type;
    
    struct token token2 = parse_input_for_tok(lexer);
    
    size_t act2 = 5;
    size_t exp2 = lexer->pos;
    size_t act_type2 = TOKEN_WORDS;
    size_t exp_type2 = token2.type;

    struct token token3 = parse_input_for_tok(lexer);
    
    size_t act3 = 6;
    size_t exp3 = lexer->pos;
    size_t act_type3 = TOKEN_PAR_F;
    size_t exp_type3 = token3.type;

    struct token token4 = parse_input_for_tok(lexer);
    
    size_t act4 = 10;
    size_t exp4 = lexer->pos;
    size_t act_type4 = TOKEN_ERROR;
    size_t exp_type4 = token4.type;

    cr_expect_eq(act1, exp1, "Expected pos %zu. Got %zu.\n", act1, exp1);
    cr_expect_eq(act_type1, exp_type1, "Expected type %zu. Got type %zu.\n",
                 act_type1, exp_type1);
    cr_expect_eq(act2, exp2, "Expected pos %zu. Got %zu.\n", act2, exp2);
    cr_expect_eq(act_type2, exp_type2, "Expected type %zu. Got type %zu.\n",
                 act_type2, exp_type2);
    cr_expect_eq(act3, exp3, "Expected pos %zu. Got %zu.\n", act3, exp3);
    cr_expect_eq(act_type3, exp_type3, "Expected type %zu. Got type %zu.\n",
                 act_type3, exp_type3);
    cr_expect_eq(act4, exp4, "Expected pos %zu. Got %zu.\n", act4, exp4);
    cr_expect_eq(act_type4, exp_type4, "Expected type %zu. Got type %zu.\n",
                 act_type4, exp_type4);
    lexer_free(lexer);
}
