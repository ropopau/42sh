check_PROGRAMS = criterion

criterion_SOURCES = test.c
criterion_CPPFLAGS = -I$(top_srcdir)/src

criterion_LDADD = \
	-lcriterion \
	$(top_builddir)/src/usage/libusage.a


check-local: criterion
	./criterion
