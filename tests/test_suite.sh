#!/bin/sh

SRCBIN='./../src/42sh'

ROUGE="\033[0;31m"
VERT="\033[0;32m"
JAUNE="\033[0;33m"
BLEU="\033[0;34m"
NEUTRE="\033[0m"

echo -e "$JAUNE ======TESTS FONCTIONNELS====== $NEUTRE"


# TEST 1
echo -e "$BLEU TEST 1 $NEUTRE"
res=$($SRCBIN -c "echo Input as string")
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 1: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 1: Non Valide $NEUTRE"
fi

: << 'COMMENT'
# TEST 2
echo -e "$BLEU TEST 2 $NEUTRE"
echo "echo Input as string" > script.sh
chmod 777 script.sh

res=$($SRCBIN script.sh)
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 2: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 2: Non Valide $NEUTRE"
fi

# TEST 3
echo -e "$BLEU TEST 3 $NEUTRE"

res=$($SRCBIN < script.sh)
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 3: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 3: Non Valide $NEUTRE"
fi

# TEST 4
echo -e "$BLEU TEST4 $NEUTRE"
res=$($SRCBIN < script.sh)
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 4: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 4: Non Valide $NEUTRE"
fi



#TEST 5
echo -e "$BLEU TEST5 $NEUTRE"
res=$($SRCBIN -c "echo test;")
expected="test"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 5: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 5: Non Valide $NEUTRE"
fi

#TEST 6
echo -e "$BLEU TEST6 $NEUTRE"
res=$($SRCBIN -c "echo test1;echo test2;")
expected=$(echo test1;echo test2;)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 6: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 6: Non Valide $NEUTRE"
fi

#TEST 7
echo -e "$BLEU TEST7 $NEUTRE"
res=$($SRCBIN -c " commandunknown " 2>&1 >/dev/null)
expected="42sh: commandunknown: command not found"

if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 7: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 7: Non Valide $NEUTRE"
fi

#TEST 8
echo -e "$BLEU TEST8 $NEUTRE"
res=$($SRCBIN -c "if true; then echo bon ; else echo pas bon ; fi ")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 8: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 8: Non Valide $NEUTRE"
fi

#TEST 9
echo -e "$BLEU TEST9 $NEUTRE"
res=$($SRCBIN -c "if false; then echo pas bon ; else echo bon ; fi")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 9: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 9: Non Valide $NEUTRE"
fi

#TEST 10
echo -e "$BLEU TEST10 $NEUTRE"
res=$($SRCBIN -c "if echo test ; then echo bon ; else echo pas bon ; fi ")
expected=$(if echo test ; then echo bon ; else echo pas bon ; fi)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 10: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 10: Non Valide $NEUTRE"
fi

#TEST 11
echo -e "$BLEU TEST11 $NEUTRE"
echo -e "echo toto\necho tata" > script.sh
chmod 777 script.sh

res=$($SRCBIN script.sh)
expected="toto"$'\n'"tata"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 11: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 11: Non Valide $NEUTRE"
fi

#TEST 12
echo -e "$BLEU TEST12 $NEUTRE"
res=$($SRCBIN -c " if false;true ; then echo bon ; else echo pas bon ; fi ")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 12: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 12: Non Valide $NEUTRE"
fi

#TEST 13
echo -e "$BLEU TEST13 $NEUTRE"
res=$($SRCBIN -c "if true ; then echo bon ; echo bon 2 ; else pas bon ; fi  ")
expected=$(if true ; then echo bon ; echo bon 2 ; else pas bon ; fi  )
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 13: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 13: Non Valide $NEUTRE"
fi


#TEST 14
echo -e "$BLEU TEST14 $NEUTRE"
res=$($SRCBIN -c "if false ; then echo bon ; elif true;then echo bon ; fi")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 14: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 14: Non Valide $NEUTRE"
fi

#TEST 15
echo -e "$BLEU TEST15 $NEUTRE"
res=$($SRCBIN -c "if false ; then echo pas bon ; elif false ; then echo pas bon; else echo bon; fi")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 15: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 15: Non Valide $NEUTRE"
fi

#TEST 16
echo -e "$BLEU TEST16 $NEUTRE"
res=$($SRCBIN -c "if true then echo yes fi")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 16: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 16: Non Valide $NEUTRE"
fi

#TEST 17
echo -e "$BLEU TEST17 $NEUTRE"
res=$($SRCBIN -c "if true ;then echo yes fi")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 17: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 17: Non Valide $NEUTRE"
fi

#TEST 18
echo -e "$BLEU TEST18 $NEUTRE"
res=$($SRCBIN -c "if true ;then echo yes ;fi")
expected="yes"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 18: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 18: Non Valide $NEUTRE"
fi

#TEST 19
echo -e "$BLEU TEST19 $NEUTRE"
res=$($SRCBIN -c "while true do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 19: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 19: Non Valide $NEUTRE"
fi

#TEST 20
echo -e "$BLEU TEST20 $NEUTRE"
res=$($SRCBIN -c "while true ;do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 20: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 20: Non Valide $NEUTRE"
fi

#TEST 21
#echo -e "$BLEU TEST21 $NEUTRE"
#res=$($SRCBIN -c "while true;false;do echo yes ;done")
#expected="yes"
#if [ "$res" = "$expected" ]; then
#    echo -e "$VERT Test 21: Valide $NEUTRE"
#else
#    echo -e "$ROUGE Test 21: Non Valide $NEUTRE"
#fi

#TEST 22
echo -e "$BLEU TEST22 $NEUTRE"
res=$($SRCBIN -c "until false do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 22: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 22: Non Valide $NEUTRE"
fi

#TEST 23
echo -e "$BLEU TEST23 $NEUTRE"
res=$($SRCBIN -c "until false ;do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 23: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 23: Non Valide $NEUTRE"
fi

#TEST 24
#echo -e "$BLEU TEST24 $NEUTRE"
#res=$($SRCBIN -c "until false ;do echo yes ;done")
#expected="yes"
#if [ "$res" = "$expected" ]; then
#    echo -e "$VERT Test 24: Valide $NEUTRE"
#else
#    echo -e "$ROUGE Test 24: Non Valide $NEUTRE"
#fi

#TEST 25
echo -e "$BLEU TEST25 $NEUTRE"
res=$($SRCBIN -c "echo Hallo | tr a e")
expected="Hello"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 25: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 25: Non Valide $NEUTRE"
fi

#TEST 26
echo -e "$BLEU TEST26 $NEUTRE"
res=$($SRCBIN -c "echo Hallo | tr a e | tr l f")
expected="Heffo"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 26: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 26: Non Valide $NEUTRE"
fi

#TEST 27
echo -e "$BLEU TEST27 $NEUTRE"
res=$($SRCBIN -c "echo Hallo | tr a e | tr l f | tr o i")
expected="Heffi"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 27: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 27: Non Valide $NEUTRE"
fi

COMMENT
