lib_LIBRARIES = libparser.a

libparser_a_SOURCES =  \
					   parser.c \
					   parser.h \
					   token.h \
					   ast.c \
					   ast.h \
					   parser_list.c \
					   parser_simple_command.c

libparser_a_CPPFLAGS = -I$(top_srcdir)/src

libparser_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

check-local:
	@echo --- TEST LIBPARSER.A ---
	@./tests/nimp.sh

noinst_LIBRARIES = libparser.a
