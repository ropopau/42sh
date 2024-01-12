lib_LIBRARIES = libparser.a

libparser_a_SOURCES =  \
						parser.c \
						parser.h \
						ast.c \
						ast.h \
						parser_list.c \
						parser_simple_command.c \
					 	parser_co_list.c \
						parser_if.c

libparser_a_CPPFLAGS = -I$(top_srcdir)/src

libparser_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

noinst_LIBRARIES = libparser.a
