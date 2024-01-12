check_PROGRAMS = criterion

criterion_SOURCES = test.c
criterion_CPPFLAGS = -I$(top_srcdir)/src

criterion_LDADD = \
	-lcriterion \
	$(top_builddir)/src/builtins/echo/libecho.a \
	$(top_builddir)/src/builtins/bool/libdbool.a 

check-local: criterion
	./criterion
