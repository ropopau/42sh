#!/bin/sh

make clean
make distclean
sudo rm -fr tests/Makefile.in aclocal.m4 autom4te.cache/ config.log install-sh Makefile Makefile.in src/Makefile src/Makefile.in src/lexer/Makefile.in src/lexer/Makefile ar-lib compile config.status configure~ depcomp ltmain.sh missing configure src/parser/Makefile src/parser/Makefile.in 42sh-1.0*
