# define the sub directories

SUBDIRS = lexer \
      parser \
	  builtins/echo \
	  builtins/bool \
	  eval \
	  usage

bin_PROGRAMS = 42sh

42sh_SOURCES = 42sh.c

42sh_CPPFLAGS = -I%D%

42sh_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

42sh_LDADD =  \
	   usage/libusage.a \
	   eval/libeval.a \
       lexer/liblexer.a \
       parser/libparser.a \
	   builtins/echo/libecho.a \
	   builtins/bool/libdbool.a 
