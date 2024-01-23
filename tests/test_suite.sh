#!/bin/sh

SRCBIN='./../src/42sh'

ROUGE="\033[0;31m"
VERT="\033[0;32m"
JAUNE="\033[0;33m"
BLEU="\033[0;34m"
NEUTRE="\033[0m"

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
expected=$(echo test1;echo test2;)
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 6: Valide $NEUTRE"
else
    echo "$ROUGE Test 6: Non Valide $NEUTRE"
fi

#TEST 7
echo "$BLEU TEST7 $NEUTRE"
res=$($SRCBIN -c " commandunknown " 2>&1 >/dev/null)
expected="42sh: commandunknown: command not found"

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

#TEST 16
echo "$BLEU TEST16 $NEUTRE"
res=$($SRCBIN -c "if true then echo yes fi")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 16: Valide $NEUTRE"
else
    echo "$ROUGE Test 16: Non Valide $NEUTRE"
fi

#TEST 17
echo "$BLEU TEST17 $NEUTRE"
res=$($SRCBIN -c "if true ;then echo yes fi")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 17: Valide $NEUTRE"
else
    echo "$ROUGE Test 17: Non Valide $NEUTRE"
fi

#TEST 18
echo "$BLEU TEST18 $NEUTRE"
res=$($SRCBIN -c "if true ;then echo yes ;fi")
expected="yes"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 18: Valide $NEUTRE"
else
    echo "$ROUGE Test 18: Non Valide $NEUTRE"
fi

#TEST 19
echo "$BLEU TEST19 $NEUTRE"
res=$($SRCBIN -c "while true do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 19: Valide $NEUTRE"
else
    echo "$ROUGE Test 19: Non Valide $NEUTRE"
fi

#TEST 20
echo "$BLEU TEST20 $NEUTRE"
res=$($SRCBIN -c "while true ;do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 20: Valide $NEUTRE"
else
    echo "$ROUGE Test 20: Non Valide $NEUTRE"
fi

#TEST 21
#echo "$BLEU TEST21 $NEUTRE"
#res=$($SRCBIN -c "while true;false;do echo yes ;done")
#expected="yes"
#if [ "$res" = "$expected" ]; then
#    echo "$VERT Test 21: Valide $NEUTRE"
#else
#    echo "$ROUGE Test 21: Non Valide $NEUTRE"
#fi

#TEST 22
echo "$BLEU TEST22 $NEUTRE"
res=$($SRCBIN -c "until false do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 22: Valide $NEUTRE"
else
    echo "$ROUGE Test 22: Non Valide $NEUTRE"
fi

#TEST 23
echo "$BLEU TEST23 $NEUTRE"
res=$($SRCBIN -c "until false ;do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 23: Valide $NEUTRE"
else
    echo "$ROUGE Test 23: Non Valide $NEUTRE"
fi

#TEST 24
#echo "$BLEU TEST24 $NEUTRE"
#res=$($SRCBIN -c "until false ;do echo yes ;done")
#expected="yes"
#if [ "$res" = "$expected" ]; then
#    echo "$VERT Test 24: Valide $NEUTRE"
#else
#    echo "$ROUGE Test 24: Non Valide $NEUTRE"
#fi

#TEST 25
echo "$BLEU TEST25 $NEUTRE"
res=$($SRCBIN -c "echo Hallo | tr a e")
expected="Hello"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 25: Valide $NEUTRE"
else
    echo "$ROUGE Test 25: Non Valide $NEUTRE"
fi

#TEST 26
echo "$BLEU TEST26 $NEUTRE"
res=$($SRCBIN -c "echo Hallo | tr a e | tr l f")
expected="Heffo"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 26: Valide $NEUTRE"
else
    echo "$ROUGE Test 26: Non Valide $NEUTRE"
fi

#TEST 27
echo "$BLEU TEST27 $NEUTRE"
res=$($SRCBIN -c "echo Hallo | tr a e | tr l f | tr o i")
expected="Heffi"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 27: Valide $NEUTRE"
else
    echo "$ROUGE Test 27: Non Valide $NEUTRE"
fi

#TEST 28 
echo "$BLEU TEST28 $NEUTRE // Empty command 1"
res=$($SRCBIN -c ";")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 28: Valide $NEUTRE"
else
    echo "$ROUGE Test 28: Non Valide $NEUTRE"
fi


#TEST 29 
echo "$BLEU TEST29 $NEUTRE // Empty command 2"
res=$($SRCBIN -c "echo toto 1 ;; echo toto2")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 29: Valide $NEUTRE"
else
    echo "$ROUGE Test 29: Non Valide $NEUTRE"
fi




#TEST 30 
echo "$BLEU TEST30 $NEUTRE // inline_comment"
res=$($SRCBIN -c "echo my name #is toto")
expected=$(bash --posix -c "echo my name #is toto")
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 30: Valide $NEUTRE"
else
    echo "$ROUGE Test 30: Non Valide $NEUTRE"
fi

#TEST 31 
echo "$BLEU TEST31 $NEUTRE // just_a_comment"
res=$($SRCBIN -c "#echo my name is toto")
expected=$(bash --posix -c "#echo my name is toto")
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 31: Valide $NEUTRE"
else
    echo "$ROUGE Test 31: Non Valide $NEUTRE"
fi


#TEST 32
echo "$BLEU TEST32 $NEUTRE // bad_if1"
res=$($SRCBIN -c "if true")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 32: Valide $NEUTRE"
else
    echo "$ROUGE Test 32: Non Valide $NEUTRE"
fi

#TEST 33
echo "$BLEU TEST32 $NEUTRE // bad_if2"
res=$($SRCBIN -c "if true then echo yes")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 33: Valide $NEUTRE"
else
    echo "$ROUGE Test 33: Non Valide $NEUTRE"
fi


#TEST 33
echo "$BLEU TEST33 $NEUTRE // bad_if3"
res=$($SRCBIN -c "if true then echo yes else echo no")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 33: Valide $NEUTRE"
else
    echo "$ROUGE Test 33: Non Valide $NEUTRE"
fi


#TEST 34
echo "$BLEU TEST34 $NEUTRE // bad_if4"
res=$($SRCBIN -c "if true then echo yes else echo no fi")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 34: Valide $NEUTRE"
else
    echo "$ROUGE Test 34: Non Valide $NEUTRE"
fi


#TEST 35
echo "$BLEU TEST35 $NEUTRE // bad_if5"
res=$($SRCBIN -c "if true ;then fi")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 35: Valide $NEUTRE"
else
    echo "$ROUGE Test 35: Non Valide $NEUTRE"
fi

#TEST 36
echo "$BLEU TEST36 $NEUTRE // return value unknown command"
res=$($($SRCBIN -c "echa"); echo $?)
expected="127"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 36: Valide $NEUTRE"
else
    echo "$ROUGE Test 36: Non Valide $NEUTRE"
fi

#TEST 37
echo "$BLEU TEST37 $NEUTRE // return value bad if"
res=$($($SRCBIN -c "if true "); echo $?)
expected="2"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 37: Valide $NEUTRE"
else
    echo "$ROUGE Test 37: Non Valide $NEUTRE"
fi
