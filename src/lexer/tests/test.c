#include <criterion/criterion.h>
#include <stdio.h>
#include <stdlib.h>

#include "../src/lexer/lexer.h"

Test(lexer, lexer_new)
{
    FILE *file = fopen("test-lexer/new.txt", "r");
    struct lexer *lexer = lexer_new(file);
    size_t act = 0;
    size_t exp = lexer->pos;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
}

Test(parse_input, simple_parse_input)
{
    FILE *file = fopen("test-lexer/parse_input_for_tok.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;

    size_t act_type = 0;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, multiple_parse)
{
    FILE *file = fopen("test-lexer/parse_input_for_tok.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);

    size_t act = 2;
    size_t exp = lexer->pos;

    size_t act_type = 0;
    size_t exp_type = token.type;

    struct token token2 = parse_input_for_tok(lexer);

    size_t act_2 = 7;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = 1;
    size_t exp_type_2 = token2.type;

    struct token token3 = parse_input_for_tok(lexer);

    size_t act_3 = 12;
    size_t exp_3 = lexer->pos;

    size_t act_type_3 = 3;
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
    FILE *file = fopen("test-lexer/pv_just_after_a_word.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;

    size_t act_type = 8;
    size_t exp_type = token.type;

    struct token token2 = parse_input_for_tok(lexer);
    size_t act_2 = 5;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = 5;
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
    FILE *file = fopen("test-lexer/parse_if.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;

    size_t act_type = 0;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_then)
{
    FILE *file = fopen("test-lexer/parse_then.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;

    size_t act_type = 1;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_elif)
{
    FILE *file = fopen("test-lexer/parse_elif.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;

    size_t act_type = 2;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_else)
{
    FILE *file = fopen("test-lexer/parse_else.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;

    size_t act_type = 3;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_fi)
{
    FILE *file = fopen("test-lexer/parse_fi.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;

    size_t act_type = 4;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}
Test(parse_input, parse_pv)
{
    FILE *file = fopen("test-lexer/parse_pv.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 1;
    size_t exp = lexer->pos;

    size_t act_type = 5;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}


Test(parse_input, parse_bn)
{
    FILE *file = fopen("test-lexer/parse_bn.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 1;
    size_t exp = lexer->pos;

    size_t act_type = 6;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_apo)
{
    FILE *file = fopen("test-lexer/parse_apo.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 0;
    size_t exp = lexer->pos;

    size_t act_type = 10;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, two_apo)
{
    FILE *file = fopen("test-lexer/two_apo.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;

    size_t act_type = 7;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_words)
{
    FILE *file = fopen("test-lexer/parse_words.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 6;
    size_t exp = lexer->pos;

    size_t act_type = 8;
    size_t exp_type = token.type;
    free(token.value);
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(parse_input, parse_eof)
{
    FILE *file = fopen("test-lexer/parse_eof.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 0;
    size_t exp = lexer->pos;

    size_t act_type = 9;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

/*Test(parse_input, parse_error)
{
    FILE *file = fopen("test-lexer/parse_error.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 0;
    size_t exp = lexer->pos;

    size_t act_type = 10;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
act_type, exp_type); lexer_free(lexer);
}*/

Test(lexer_peek, first_peek)
{
    FILE *file = fopen("test-lexer/first_peek.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_peek(lexer);
    size_t act = 0;
    size_t exp = lexer->pos;

    size_t act_type = 8;
    size_t exp_type = token.type;
    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);
    lexer_free(lexer);
}

Test(lexer_peek, peek_then)
{
    FILE *file = fopen("test-lexer/parse_then.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_peek(lexer);
    size_t act = 0;
    size_t exp = lexer->pos;

    size_t act_type = 1;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
act_type, exp_type);
    lexer_free(lexer);
}

Test(lexer_peek, peek_two_apo)
{
    FILE *file = fopen("test-lexer/two_apo.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_peek(lexer);
    size_t act = 0;
    size_t exp = lexer->pos;

    size_t act_type = 7;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
act_type, exp_type);
    lexer_free(lexer);
}


Test(lexer_peek, peek_with_comments)
{
    FILE *file = fopen("test-lexer/peek_with_comments.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_peek(lexer);
    size_t act = 23;
    size_t exp = lexer->pos;

    size_t act_type = 8;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
act_type, exp_type);
    lexer_free(lexer);
}


Test(lexer_peek, peek_after_parse)
{
    FILE *file = fopen("test-lexer/peek_after_parse.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;

    size_t act_type = 8;
    size_t exp_type = token.type;

    struct token token2 = lexer_peek(lexer);
    size_t act_2 = 4;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = 0;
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
    FILE *file = fopen("test-lexer/peek_multiple_times.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;

    size_t act_type = 8;
    size_t exp_type = token.type;

    struct token token2 = lexer_peek(lexer);
    size_t act_2 = 4;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = 0;
    size_t exp_type_2 = token2.type;

    struct token token3 = lexer_peek(lexer);
    size_t act_3 = 4;
    size_t exp_3 = lexer->pos;

    size_t act_type_3 = 0;
    size_t exp_type_3 = token3.type;

    struct token token4 = lexer_peek(lexer);
    size_t act_4 = 4;
    size_t exp_4 = lexer->pos;

    size_t act_type_4 = 0;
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
    FILE *file = fopen("test-lexer/first_pop.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_pop(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;

    size_t act_type = 0;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
                 act_type, exp_type);

    lexer_free(lexer);
}

Test(lexer_pop, pop_words)
{
    FILE *file = fopen("test-lexer/pop_words.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = parse_input_for_tok(lexer);
    size_t act = 4;
    size_t exp = lexer->pos;

    size_t act_type = 8;
    size_t exp_type = token.type;

    struct token token2 = lexer_pop(lexer);
    size_t act_2 = 9;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = 8;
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
    FILE *file = fopen("test-lexer/peek_with_comments.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_pop(lexer);
    size_t act = 27;
    size_t exp = lexer->pos;

    size_t act_type = 8;
    size_t exp_type = token.type;

    cr_expect_eq(act, exp, "Expected pos %zu. Got %zu.\n", act, exp);
    cr_expect_eq(act_type, exp_type, "Expected type %zu. Got type %zu.\n",
act_type, exp_type);
    lexer_free(lexer);
}

Test(lexer_pop, multiple_pop)
{
    FILE *file = fopen("test-lexer/multiple_pop.txt", "r");
    struct lexer *lexer = lexer_new(file);
    struct token token = lexer_pop(lexer);
    size_t act = 2;
    size_t exp = lexer->pos;

    size_t act_type = 0;
    size_t exp_type = token.type;

    struct token token2 = lexer_pop(lexer);
    size_t act_2 = 7;
    size_t exp_2 = lexer->pos;

    size_t act_type_2 = 1;
    size_t exp_type_2 = token2.type;

    struct token token3 = lexer_pop(lexer);
    size_t act_3 = 12;
    size_t exp_3 = lexer->pos;

    size_t act_type_3 = 3;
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
