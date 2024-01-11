lib_LIBRARIES = libeval.a

libeval_a_SOURCES =  \
					   eval_ast.c \
					   eval.h \
					   eval_list.c \
					   eval_simple_command.c

libeval_a_CPPFLAGS = -I$(top_srcdir)/src

libeval_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

check-local:
	@echo --- TEST LIBEVAL.A ---
	@./tests/nimp.sh

noinst_LIBRARIES = libeval.a
