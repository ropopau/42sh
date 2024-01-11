lib_LIBRARIES = libdbool.a

libdbool_a_SOURCES =  \
					   dbool.c \
					   dbool.h

libdbool_a_CPPFLAGS = -I$(top_srcdir)/src

libdbool_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

check-local:
	@echo --- TEST LIBDBOOL.A ---
	@./tests/nimp.sh

noinst_LIBRARIES = libdbool.a
