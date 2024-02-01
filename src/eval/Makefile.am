lib_LIBRARIES = libeval.a

libeval_a_SOURCES =  \
					   eval_ast.c \
					   eval.h \
					   eval_list.c \
					   eval_simple_command.c \
					   eval_co_list.c \
					   eval_if.c \
					   eval_while.c \
					   eval_until.c \
					   eval_pipe.c \
					   eval_redirection.c \
					   eval_and_or.c \
					   eval_func.c \
					   eval_var_and_redir.c \
					   eval_for.c

libeval_a_CPPFLAGS = -I$(top_srcdir)/src

libeval_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

noinst_LIBRARIES = libeval.a
