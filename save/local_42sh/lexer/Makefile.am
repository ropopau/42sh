lib_LIBRARIES = liblexer.a

liblexer_a_SOURCES =  \
					   lexer.c \
					   lexer.h \
					   token.h

liblexer_a_CPPFLAGS = -I$(top_srcdir)/src

liblexer_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

check-local:
	@echo --- TEST LIBLEXER.A ---
	@./tests/nimp.sh

noinst_LIBRARIES = liblexer.a
