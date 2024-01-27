# define the sub directories

SUBDIRS = lexer \
      parser \
	  builtins \
	  eval \
	  usage \
	  misc

bin_PROGRAMS = 42sh

42sh_SOURCES = 42sh.c

42sh_CPPFLAGS = -I%D%

42sh_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

42sh_LDADD =  \
	   usage/libusage.a \
	   eval/libeval.a \
       lexer/liblexer.a \
       parser/libparser.a \
	   misc/hash_map/libhashmap.a \
	   misc/expansions/libexpand.a \
	   builtins/echo/libecho.a \
	   builtins/bool/libdbool.a \
	   builtins/cd/libcd.a \
	   builtins/exit/libexit.a \
	   builtins/export/libexport.a \
	   builtins/unset/libunset.a \
	   builtins/dot/libdot.a 
