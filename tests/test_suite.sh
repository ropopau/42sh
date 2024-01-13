#!/bin/sh

SRCBIN='./../src/42sh'

ROUGE='\033[0;31m'
VERT='\033[0;32m'
JAUNE='\033[0;33m'
BLEU='\033[0;34m'
NEUTRE='\033[0m'

echo "$JAUNE ======TESTS FONCTIONNELS====== $NEUTRE"


# TEST 1
echo "$BLEU TEST 1 $NEUTRE"
res=$($SRCBIN -c "echo Input as string")
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 1: Valide $NEUTRE"
else
    echo "$ROUGE Test 1: Non Valide $NEUTRE"
fi

# TEST 2
echo "$BLEU TEST 2 $NEUTRE"
echo "echo Input as string" > script.sh
chmod 777 script.sh

res=$($SRCBIN script.sh)
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 2: Valide $NEUTRE"
else
    echo "$ROUGE Test 2: Non Valide $NEUTRE"
fi

# TEST 3
echo "$BLEU TEST 3 $NEUTRE"

res=$($SRCBIN < script.sh)
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 3: Valide $NEUTRE"
else
    echo "$ROUGE Test 3: Non Valide $NEUTRE"
fi

# TEST 4
echo "$BLEU TEST4 $NEUTRE"
res=$($SRCBIN < script.sh)
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 4: Valide $NEUTRE"
else
    echo "$ROUGE Test 4: Non Valide $NEUTRE"
fi



#TEST 5
echo "$BLEU TEST5 $NEUTRE"
res=$($SRCBIN -c "echo test;")
expected="test"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 5: Valide $NEUTRE"
else
    echo "$ROUGE Test 5: Non Valide $NEUTRE"
fi

#TEST 6
echo "$BLEU TEST6 $NEUTRE"
res=$($SRCBIN -c "echo test1;echo test2;")
echo $res
expected=$(echo test1;echo test2;)
echo $expected
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 6: Valide $NEUTRE"
else
    echo "$ROUGE Test 6: Non Valide $NEUTRE"
fi

#TEST 7
echo "$BLEU TEST7 $NEUTRE"
res=$($SRCBIN -c " commandunknown " 2>&1 >/dev/null)
expected="42sh: commandunknown: command not found"

echo ==1==$res
echo ==2==$expected
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 7: Valide $NEUTRE"
else
    echo "$ROUGE Test 7: Non Valide $NEUTRE"
fi

#TEST 8
echo "$BLEU TEST8 $NEUTRE"
res=$($SRCBIN -c "if true; then echo bon ; else echo pas bon ; fi ")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 8: Valide $NEUTRE"
else
    echo "$ROUGE Test 8: Non Valide $NEUTRE"
fi

#TEST 9
echo "$BLEU TEST9 $NEUTRE"
res=$($SRCBIN -c "if false; then echo pas bon ; else echo bon ; fi")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 9: Valide $NEUTRE"
else
    echo "$ROUGE Test 9: Non Valide $NEUTRE"
fi

#TEST 10
echo "$BLEU TEST10 $NEUTRE"
res=$($SRCBIN -c "if echo test ; then echo bon ; else echo pas bon ; fi ")
expected=$(if echo test ; then echo bon ; else echo pas bon ; fi)
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 10: Valide $NEUTRE"
else
    echo "$ROUGE Test 10: Non Valide $NEUTRE"
fi

#TEST 11
echo "$BLEU TEST11 $NEUTRE"
res=$($SRCBIN -c "if echo test;echas ; then echo pas bon ; else echo bon ; fi " 2>&1 >/dev/null)
echo $res
expected="test\n42sh: echas: command not found\nbon"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 11: Valide $NEUTRE"
else
    echo "$ROUGE Test 11: Non Valide $NEUTRE"
fi

#TEST 12
echo "$BLEU TEST12 $NEUTRE"
res=$($SRCBIN -c " if false;true ; then echo bon ; else echo pas bon ; fi ")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 12: Valide $NEUTRE"
else
    echo "$ROUGE Test 12: Non Valide $NEUTRE"
fi

#TEST 13
echo "$BLEU TEST13 $NEUTRE"
res=$($SRCBIN -c "if true ; then echo bon ; echo bon 2 ; else pas bon ; fi  ")
expected=$(if true ; then echo bon ; echo bon 2 ; else pas bon ; fi  )
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 13: Valide $NEUTRE"
else
    echo "$ROUGE Test 13: Non Valide $NEUTRE"
fi


#TEST 14
echo "$BLEU TEST14 $NEUTRE"
res=$($SRCBIN -c "if false ; then echo bon ; elif true;then echo bon ; fi")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 14: Valide $NEUTRE"
else
    echo "$ROUGE Test 14: Non Valide $NEUTRE"
fi

#TEST 15
echo "$BLEU TEST15 $NEUTRE"
res=$($SRCBIN -c "if false ; then echo pas bon ; elif false ; then echo pas bon; else echo bon; fi")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 15: Valide $NEUTRE"
else
    echo "$ROUGE Test 15: Non Valide $NEUTRE"
fi
