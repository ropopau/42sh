lib_LIBRARIES = libecho.a

libecho_a_SOURCES =  \
					   echo.c \
					   echo.h \

libecho_a_CPPFLAGS = -I$(top_srcdir)/src

libecho_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

check-local:
	@echo --- TEST LIBECHO.A ---
	@./tests/nimp.sh

noinst_LIBRARIES = libecho.a
