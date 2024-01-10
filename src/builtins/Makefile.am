lib_LIBRARIES = libbuiltins.a

libbuiltins_a_SOURCES =  \
					   echo/echo.c \
					   echo/echo.h \
					   dbool/dbool.c \
					   dbool/dbool.h

libbuiltins_a_CPPFLAGS = -I$(top_srcdir)/src

libbuiltins_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

check-local:
	@echo --- TEST LIBBUILTINS.A ---
	@./tests/nimp.sh

noinst_LIBRARIES = libbuiltins.a
