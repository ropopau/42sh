SUBDIRS = tests
lib_LIBRARIES = libusage.a

libusage_a_SOURCES =  \
					   usage.c \
					   usage.h 

libusage_a_CPPFLAGS = -I$(top_srcdir)/src

libusage_a_CFLAGS = -std=c99 -Werror -Wall -Wextra -Wvla -pedantic

noinst_LIBRARIES = libusage.a
