lib_LIBRARIES = libbuildins.a

libbuildins_a_SOURCES =  \
					   echo/echo.c \
					   echo/echo.h \

libbuildins_a_CPPFLAGS = -I$(top_srcdir)/src

libbuildins_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

check-local:
	@echo --- TEST LIBBUILDINS.A ---
	@./tests/nimp.sh

noinst_LIBRARIES = libbuildins.a
