bin_PROGRAMS = 42sh
42sh_SOURCES = src/42sh.c \
	src/parser/parser.c src/parser/parser.h \
	src/parser/ast.c src/parser/ast.h \
	src/parser/parser_list.c src/parser/parser_simple_command.c \
	src/lexer/lexer.c src/lexer/lexer.h src/lexer/token.h \
	src/builtins/echo/echo.c src/builtins/echo/echo.h \
	src/builtins/bool/dbool.c src/builtins/bool/dbool.h \
	src/eval/eval_ast.c src/eval/eval_list.c src/eval/eval_simple_command.c \
	src/usage/usage.c src/usage/usage.h 

42sh_CFLAGS = -Wall -Werror -Wextra -std=c99 -pedantic
42sh_CPPFLAGS = -Isrc

