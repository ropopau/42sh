check_PROGRAMS = criterion

criterion_SOURCES = test.c
criterion_CPPFLAGS = -I$(top_srcdir)/src

criterion LDADD = \
	-lcriterion \
	$(top_srcdir)/src/parser/libparser.a \
	$(top_srcdir)/src/lexer/liblexer.a \
	$(top_srcdir)/src/builtins/echo/libecho.a \
	$(top_srcdir)/src/builtins/bool/libdbool.a

check-local: criterion
	./criterion
