lib_LIBRARIES = libparser.a

libparser_a_SOURCES =  \
						parser.c \
						parser.h \
						ast.c \
						ast.h \
						parser_list.c \
						parser_varlist.c \
						parser_simple_command.c \
					 	parser_co_list.c \
						parser_if.c \
						parser_while.c \
						parser_until.c \
						parser_and_or.c \
						parser_for.c \
						parser_redirection.c \
						parser_parse_and_or.c \
						parser_parse_command.c \
						parser_parse_compound_list.c \
						parser_parse_element.c \
						parser_parse_else_clause.c \
						parser_parse_list.c \
						parser_parse_pipeline.c \
						parser_parse_rule_if.c \
						parser_parse_rule_while.c \
						parser_parse_rule_until.c \
						parser_parse_rule_for.c \
						parser_parse_shell_command.c \
						parser_parse_simple_command.c \
						parser_parse_simple_command.c \
						parser_parse_redirection.c \
						parser_parse_prefix.c 

libparser_a_CPPFLAGS = -I$(top_srcdir)/src

libparser_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

noinst_LIBRARIES = libparser.a
