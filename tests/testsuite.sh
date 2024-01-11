#!/bin/sh

DIR='tests'
cd $DIR
RESULTAT=".res.out"
TEST=".test.out"
TRASH=".trash.out"

# LES VALEURS DE RETOURS

# PAS UN DOSSIER
../myfind e 2> /dev/null
echo $? > "$RESULTAT"
echo 1 > "$TEST"
diff "$RESULTAT" "$TEST"

# SANS ARG
../myfind > $TRASH
echo $? > "$RESULTAT"
echo 0 > "$TEST"
diff "$RESULTAT" "$TEST"

# OK
../myfind testdir > $TRASH
echo $? > "$RESULTAT"
echo 0 > "$TEST"
diff "$RESULTAT" "$TEST"

# LES OUTPUTS

# UN DOSSIER
../myfind testdir > "$RESULTAT" 
find testdir > "$TEST"
diff "$RESULTAT" "$TEST"


# SANS ARG
../myfind > "$RESULTAT" 
find > "$TEST"
diff "$RESULTAT" "$TEST"

# NAME ET NAME
../myfind -name "*r" -name "*a*" > "$RESULTAT" 
find -name "*r" -name '*a*' > "$TEST"
diff "$RESULTAT" "$TEST"

# Directory file name
../myfind ./testdir/bar -name "ha1" > "$RESULTAT" 
find ./testdir/bar -name 'ha1' > "$TEST"
diff "$RESULTAT" "$TEST"


# one slash
../myfind ./testdir -name "testdir" > "$RESULTAT" 
find ./testdir -name 'testdir' > "$TEST"
diff "$RESULTAT" "$TEST"

# many slash
../myfind .///testdir//// -name "testdir" > "$RESULTAT" 
find .///testdir//// -name 'testdir' > "$TEST"
diff "$RESULTAT" "$TEST"

# many slash 2
../myfind ./// -name "ha1" > "$RESULTAT" 
find ./// -name "ha1" > "$TEST" 
diff "$RESULTAT" "$TEST"


# MIX 1
../myfind ./// -name "ha1" -type f -o -print > "$RESULTAT" 
find ./// -name "ha1" -type f -o -print > "$TEST" 
diff "$RESULTAT" "$TEST"

# MIX 2
../myfind ./// -name "ha1" -print -o -type d -print > "$RESULTAT" 
find ./// -name "ha1" -print -o -type d -print > "$TEST" 
diff "$RESULTAT" "$TEST"


rm -f $RESULTAT
rm -f $TEST
rm -f $TRASH
