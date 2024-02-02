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
res=$(env -i $SRCBIN -c "echo Input as string")
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 1: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 1: Non Valide $NEUTRE"
fi

# TEST 2
echo -e "$BLEU TEST 2 $NEUTRE"
echo "echo Input as string" > script.sh
chmod 777 script.sh

res=$(env -i $SRCBIN script.sh)
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 2: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 2: Non Valide $NEUTRE"
fi

# TEST 3
echo -e "$BLEU TEST 3 $NEUTRE"

res=$(env -i $SRCBIN < script.sh)
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 3: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 3: Non Valide $NEUTRE"
fi

# TEST 4
echo -e "$BLEU TEST4 $NEUTRE"
res=$(env -i $SRCBIN < script.sh)
expected="Input as string"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 4: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 4: Non Valide $NEUTRE"
fi


#TEST 5
echo -e "$BLEU TEST5 $NEUTRE"
res=$(env -i $SRCBIN -c "echo test;")
expected="test"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 5: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 5: Non Valide $NEUTRE"
fi

#TEST 6
echo -e "$BLEU TEST6 $NEUTRE"
res=$(env -i $SRCBIN -c "echo test1;echo test2;")
expected=$(echo test1;echo test2;)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 6: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 6: Non Valide $NEUTRE"
fi

#TEST 7
echo -e "$BLEU TEST7 $NEUTRE"
res=$(env -i $SRCBIN -c " commandunknown " 2>&1 >/dev/null)
expected="42sh: commandunknown: command not found"

if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 7: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 7: Non Valide $NEUTRE"
fi

#TEST 8
echo -e "$BLEU TEST8 $NEUTRE"
res=$(env -i $SRCBIN -c "if true; then echo bon ; else echo pas bon ; fi ")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 8: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 8: Non Valide $NEUTRE"
fi

#TEST 9
echo -e "$BLEU TEST9 $NEUTRE"
res=$(env -i $SRCBIN -c "if false; then echo pas bon ; else echo bon ; fi")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 9: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 9: Non Valide $NEUTRE"
fi

#TEST 10
echo -e "$BLEU TEST10 $NEUTRE"
res=$(env -i $SRCBIN -c "if echo test ; then echo bon ; else echo pas bon ; fi ")
expected=$(if echo test ; then echo bon ; else echo pas bon ; fi)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 10: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 10: Non Valide $NEUTRE"
fi


#TEST 12
echo -e "$BLEU TEST12 $NEUTRE"
res=$(env -i $SRCBIN -c " if false;true ; then echo bon ; else echo pas bon ; fi ")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 12: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 12: Non Valide $NEUTRE"
fi

#TEST 13
echo -e "$BLEU TEST13 $NEUTRE"
res=$(env -i $SRCBIN -c "if true ; then echo bon ; echo bon 2 ; else pas bon ; fi  ")
expected=$(if true ; then echo bon ; echo bon 2 ; else pas bon ; fi  )
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 13: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 13: Non Valide $NEUTRE"
fi


#TEST 14
echo -e "$BLEU TEST14 $NEUTRE"
res=$(env -i $SRCBIN -c "if false ; then echo bon ; elif true;then echo bon ; fi")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 14: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 14: Non Valide $NEUTRE"
fi

#TEST 15
echo -e "$BLEU TEST15 $NEUTRE"
res=$(env -i $SRCBIN -c "if false ; then echo pas bon ; elif false ; then echo pas bon; else echo bon; fi")
expected="bon"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 15: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 15: Non Valide $NEUTRE"
fi

#TEST 16
echo -e "$BLEU TEST16 $NEUTRE"
res=$(env -i $SRCBIN -c "if true then echo yes fi")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 16: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 16: Non Valide $NEUTRE"
fi

#TEST 17
echo -e "$BLEU TEST17 $NEUTRE"
res=$(env -i $SRCBIN -c "if true ;then echo yes fi")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 17: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 17: Non Valide $NEUTRE"
fi

#TEST 18
echo -e "$BLEU TEST18 $NEUTRE"
res=$(env -i $SRCBIN -c "if true ;then echo yes ;fi")
expected="yes"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 18: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 18: Non Valide $NEUTRE"
fi

#TEST 19
echo -e "$BLEU TEST19 $NEUTRE"
res=$(env -i $SRCBIN -c "while true do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 19: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 19: Non Valide $NEUTRE"
fi

#TEST 20
echo -e "$BLEU TEST20 $NEUTRE"
res=$(env -i $SRCBIN -c "while true ;do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 20: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 20: Non Valide $NEUTRE"
fi

#TEST 21
#echo -e "$BLEU TEST21 $NEUTRE"
#res=$(env -i $SRCBIN -c "while true;false;do echo yes ;done")
#expected="yes"
#if [ "$res" = "$expected" ]; then
#    echo -e "$VERT Test 21: Valide $NEUTRE"
#else
#    echo -e "$ROUGE Test 21: Non Valide $NEUTRE"
#fi

#TEST 22
echo -e "$BLEU TEST22 $NEUTRE"
res=$(env -i $SRCBIN -c "until false do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 22: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 22: Non Valide $NEUTRE"
fi

#TEST 23
echo -e "$BLEU TEST23 $NEUTRE"
res=$(env -i $SRCBIN -c "until false ;do echo yes done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 23: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 23: Non Valide $NEUTRE"
fi

#TEST 24
#echo -e "$BLEU TEST24 $NEUTRE"
#res=$(env -i $SRCBIN -c "until false ;do echo yes ;done")
#expected="yes"
#if [ "$res" = "$expected" ]; then
#    echo -e "$VERT Test 24: Valide $NEUTRE"
#else
#    echo -e "$ROUGE Test 24: Non Valide $NEUTRE"
#fi

#TEST 25
echo -e "$BLEU TEST25 $NEUTRE"
res=$(env -i $SRCBIN -c "echo Hallo | tr a e")
expected="Hello"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 25: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 25: Non Valide $NEUTRE"
fi

#TEST 26
echo -e "$BLEU TEST26 $NEUTRE"
res=$(env -i $SRCBIN -c "echo Hallo | tr a e | tr l f")
expected="Heffo"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 26: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 26: Non Valide $NEUTRE"
fi

#TEST 27
echo -e "$BLEU TEST27 $NEUTRE"
res=$(env -i $SRCBIN -c "echo Hallo | tr a e | tr l f | tr o i")
expected="Heffi"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 27: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 27: Non Valide $NEUTRE"
fi

#TEST 28 
echo -e "$BLEU TEST28 $NEUTRE // Empty command 1"
res=$(env -i $SRCBIN -c ";")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 28: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 28: Non Valide $NEUTRE"
fi


#TEST 29 
echo -e "$BLEU TEST29 $NEUTRE // Empty command 2"
res=$(env -i $SRCBIN -c "echo toto 1 ;; echo toto2")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 29: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 29: Non Valide $NEUTRE"
fi

#TEST 30 
echo -e "$BLEU TEST30 $NEUTRE // inline_comment"
res=$(env -i $SRCBIN -c "echo my name #is toto")
expected=$(env -i bash --posix -c "echo my name #is toto")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 30: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 30: Non Valide $NEUTRE"
fi

#TEST 31 
echo -e "$BLEU TEST31 $NEUTRE // just_a_comment"
res=$(env -i $SRCBIN -c "#echo my name is toto")
expected=$(env -i bash --posix -c "#echo my name is toto")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 31: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 31: Non Valide $NEUTRE"
fi


#TEST 32
echo -e "$BLEU TEST32 $NEUTRE // bad_if1"
res=$(env -i $SRCBIN -c "if true")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 32: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 32: Non Valide $NEUTRE"
fi

#TEST 33
echo -e "$BLEU TEST32 $NEUTRE // bad_if2"
res=$(env -i $SRCBIN -c "if true then echo yes")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 33: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 33: Non Valide $NEUTRE"
fi


#TEST 33
echo -e "$BLEU TEST33 $NEUTRE // bad_if3"
res=$(env -i $SRCBIN -c "if true then echo yes else echo no")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 33: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 33: Non Valide $NEUTRE"
fi


#TEST 34
echo -e "$BLEU TEST34 $NEUTRE // bad_if4"
res=$(env -i $SRCBIN -c "if true then echo yes else echo no fi")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 34: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 34: Non Valide $NEUTRE"
fi


#TEST 35
echo -e "$BLEU TEST35 $NEUTRE // bad_if5"
res=$(env -i $SRCBIN -c "if true ;then fi")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 35: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 35: Non Valide $NEUTRE"
fi

#TEST 36
echo -e "$BLEU TEST36 $NEUTRE // return value unknown command"
res=$($(env -i $SRCBIN -c "echa"); echo $?)
expected="127"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 36: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 36: Non Valide $NEUTRE"
fi

#TEST 37
echo -e "$BLEU TEST37 $NEUTRE // return value bad if"
res=$($(env -i $SRCBIN -c "if true "); echo $?)
expected="2"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 37: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 37: Non Valide $NEUTRE"
fi

#TEST 38
echo -e "$BLEU TEST38 $NEUTRE // and 1"
res=$( env -i $SRCBIN -c "echo toto && echo tata")
expected=$(echo toto && echo tata)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 38: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 38: Non Valide $NEUTRE"
fi


#TEST 39
echo -e "$BLEU TEST39 $NEUTRE // and 2"
res=$( env -i $SRCBIN -c "false && echo tata")
expected=$(false && echo tata)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 39: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 39: Non Valide $NEUTRE"
fi


#TEST 40
echo -e "$BLEU TEST40 $NEUTRE // and 3"
res=$( env -i $SRCBIN -c "echa && echo tata")
expected=$(echa && echo tata)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 40: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 40: Non Valide $NEUTRE"
fi



#TEST 41
echo -e "$BLEU TEST41 $NEUTRE // or 1"
res=$( env -i $SRCBIN -c "echo toto || echo tata")
expected=$(echo toto || echo tata)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 41: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 41: Non Valide $NEUTRE"
fi


#TEST 42
echo -e "$BLEU TEST42 $NEUTRE // or 2"
res=$( env -i $SRCBIN -c "false || echo tata")
expected=$(false || echo tata)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 42: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 42: Non Valide $NEUTRE"
fi


#TEST 43
echo -e "$BLEU TEST43 $NEUTRE // or 3"
res=$( env -i $SRCBIN -c "echa || echo tata")
expected=$(echa || echo tata)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 43: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 43: Non Valide $NEUTRE"
fi


#TEST 44
echo -e "$BLEU TEST44 $NEUTRE // bad and and"
res=$( env -i $SRCBIN -c "echo toto && && echo tata ")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 44: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 44: Non Valide $NEUTRE"
fi


#TEST 45
echo -e "$BLEU TEST45 $NEUTRE // bad begin and"
res=$( env -i $SRCBIN -c " && echo tata ")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 45: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 45: Non Valide $NEUTRE"
fi


#TEST 46
echo -e "$BLEU TEST46 $NEUTRE // bad end and"
res=$( env -i $SRCBIN -c " echo toto &&  ")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 46: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 46: Non Valide $NEUTRE"
fi



#TEST 47
echo -e "$BLEU TEST47 $NEUTRE // bad or or"
res=$( env -i $SRCBIN -c "echo toto || || echo tata ")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 47: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 47: Non Valide $NEUTRE"
fi


#TEST 48
echo -e "$BLEU TEST48 $NEUTRE // bad begin or"
res=$( env -i $SRCBIN -c " || echo tata ")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 48: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 48: Non Valide $NEUTRE"
fi


#TEST 49
echo -e "$BLEU TEST49 $NEUTRE // bad end or"
res=$( env -i $SRCBIN -c " echo toto ||  ")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 49: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 49: Non Valide $NEUTRE"
fi


#TEST 50
echo -e "$BLEU TEST50 $NEUTRE // bad or pipe"
res=$( env -i $SRCBIN -c " echo toto ||  | echo tata")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 50: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 50: Non Valide $NEUTRE"
fi

#TEST 51
echo -e "$BLEU TEST51 $NEUTRE // bad or semi colomn"
res=$( env -i $SRCBIN -c " echo toto || ; echo tata")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 51: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 51: Non Valide $NEUTRE"
fi


#test 52
echo -e "$bleu test52 $neutre // bad begin pipe"
res=$( env -i $SRCBIN -c " | cat")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$vert test 52: valide $neutre"
else
    echo -e "$rouge test 52: non valide $neutre"
fi

#TEST 53
echo -e "$BLEU TEST53 $NEUTRE // bad end pipe"
res=$( env -i $SRCBIN -c " echo toto |")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 53: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 53: Non Valide $NEUTRE"
fi

#TEST 54
echo -e "$BLEU TEST54 $NEUTRE // bad triple pipe"
res=$( env -i $SRCBIN -c " echo toto | | | cat")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 54: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 54: Non Valide $NEUTRE"
fi


#TEST 55
echo -e "$BLEU TEST55 $NEUTRE // bad_until_no_body"
res=$( env -i $SRCBIN -c " until true ; do ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 55: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 55: Non Valide $NEUTRE"
fi

#TEST 56
echo -e "$BLEU TEST56 $NEUTRE // bad_until_no_condition"
res=$( env -i $SRCBIN -c " until ; do echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 56: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 56: Non Valide $NEUTRE"
fi


#TEST 57
echo -e "$BLEU TEST57 $NEUTRE // bad_until_no_do"
res=$( env -i $SRCBIN -c " until ;  echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 57: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 57: Non Valide $NEUTRE"
fi

#TEST 58
echo -e "$BLEU TEST58 $NEUTRE // bad_until_no_done"
res=$( env -i $SRCBIN -c " until ; do echo yes ;")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 58: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 58: Non Valide $NEUTRE"
fi

#TEST 59
echo -e "$BLEU TEST59 $NEUTRE // bad_until_no_second_separator"
res=$( env -i $SRCBIN -c " until ; do echo yes  done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 59: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 59: Non Valide $NEUTRE"
fi


#TEST 60
echo -e "$BLEU TEST60 $NEUTRE // bad_until_no_separator"
res=$( env -i $SRCBIN -c " until do echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 60: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 60: Non Valide $NEUTRE"
fi

#TEST 61
echo -e "$BLEU TEST61 $NEUTRE // bad_while_no_body"
res=$( env -i $SRCBIN -c " while true ; do ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 61: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 61: Non Valide $NEUTRE"
fi

#TEST 62
echo -e "$BLEU TEST62 $NEUTRE // bad_while_no_condition"
res=$( env -i $SRCBIN -c " while ; do echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 62: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 62: Non Valide $NEUTRE"
fi


#TEST 63
echo -e "$BLEU TEST63 $NEUTRE // bad_while_no_do"
res=$( env -i $SRCBIN -c " while ;  echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 63: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 63: Non Valide $NEUTRE"
fi

#TEST 64
echo -e "$BLEU TEST64 $NEUTRE // bad_while_no_done"
res=$( env -i $SRCBIN -c " while ; do echo yes ;")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 64: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 64: Non Valide $NEUTRE"
fi

#TEST 65
echo -e "$BLEU TEST65 $NEUTRE // bad_while_no_second_separator"
res=$( env -i $SRCBIN -c " while ; do echo yes  done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 65: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 65: Non Valide $NEUTRE"
fi


#TEST 66
echo -e "$BLEU TEST66 $NEUTRE // bad_while_no_separator"
res=$( env -i $SRCBIN -c " while do echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 66: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 66: Non Valide $NEUTRE"
fi

#TEST 67
echo -e "$BLEU TEST67 $NEUTRE // quoted"
res=$( env -i $SRCBIN -c " echo 'yes'")
expected="yes"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 67: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 67: Non Valide $NEUTRE"
fi


#TEST 68
echo -e "$BLEU TEST68 $NEUTRE // quoted_2"
res=$( env -i $SRCBIN -c " 'echo' 'yes'")
expected="yes"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 68: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 68: Non Valide $NEUTRE"
fi

#TEST 69
echo -e "$BLEU TEST69 $NEUTRE // single_quote_in_double_quote"
res=$( env -i $SRCBIN -c "echo "'t'oto"")
expected="toto"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 69: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 69: Non Valide $NEUTRE"
fi

#TEST 70
echo -e "$BLEU TEST70 $NEUTRE // multiple_backslash"
res=$( env -i $SRCBIN -c "echo "\toto\ttatat\\\\\eee"")
expected=$(env -i bash --posix -c "echo "\toto\ttatat\\\\\eee"")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 70: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 70: Non Valide $NEUTRE"
fi


#TEST 71
echo -e "$BLEU TEST71 $NEUTRE // quote_variable"
res=$( env -i $SRCBIN -c 'a=2 ;echo ''$a''')
expected=$(env -i bash --posix -c 'a=2 ;echo ''$a''')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 71: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 71: Non Valide $NEUTRE"
fi

#TEST 72
echo -e "$BLEU TEST72 $NEUTRE // quote_variable_2"
res=$( env -i $SRCBIN -c "echo '$a'")
expected=$( env -i bash --posix -c "echo '$a'")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 72: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 72: Non Valide $NEUTRE"
fi

#TEST 73
echo -e "$BLEU TEST73 $NEUTRE // double_quote_variable"
res=$( env -i $SRCBIN -c 'a=2; echo -e "$a"')
expected=$(env -i bash --posix -c 'a=2; echo -e "$a"')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 73: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 73: Non Valide $NEUTRE"
fi


#TEST 74
echo -e "$BLEU TEST75 $NEUTRE // double_quote_with_backslash_variable"
res=$( env -i $SRCBIN -c 'a=2; echo -e "$a\n"')
expected=$( env -i bash --posix -c 'a=2; echo -e "$a\n"')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 74: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 74: Non Valide $NEUTRE"
fi

#TEST 75
echo -e "$BLEU TEST75 $NEUTRE // backslash_variable"
res=$( env -i $SRCBIN -c 'a=2; echo $a\n')
expected=$( env -i bash --posix -c 'a=2; echo $a\n')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 75: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 75: Non Valide $NEUTRE"
fi

#TEST 76
echo -e "$BLEU TEST76 $NEUTRE // quote_backslash_variable"
res=$( env -i $SRCBIN -c 'a=2; echo '$a\n'')
expected=$( env -i bash --posix -c 'a=2; echo '$a\n'')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 76: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 76: Non Valide $NEUTRE"
fi


#TEST 77
echo -e "$BLEU TEST77 $NEUTRE // complex_echo_variable"
res=$( env -i $SRCBIN -c 'a="2 foo"; echo $a\n')
expected=$( env -i bash --posix -c 'a="2 foo"; echo $a\n')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 77: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 77: Non Valide $NEUTRE"
fi

#TEST 78
echo -e "$BLEU TEST78 $NEUTRE // complex_echo_variable_2"
res=$( env -i $SRCBIN -c 'a="2 \nf\too"; echo -e "$a\""\n')
expected=$( env -i bash --posix -c 'a="2 \nf\too"; echo -e "$a\""\n')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 78: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 78: Non Valide $NEUTRE"
fi

#TEST 79
echo -e "$BLEU TEST79 $NEUTRE // complex_echo_variable_3"
res=$( env -i $SRCBIN -c 'a="2 \nf\too"; echo "\$a\""\n')
expected=$( env -i bash --posix -c 'a="2 \nf\too"; echo "\$a\""\n')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 79: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 79: Non Valide $NEUTRE"
fi

#TEST 80
echo -e "$BLEU TEST80 $NEUTRE // simple_embrace_variable"
res=$( env -i $SRCBIN -c 'a=2; echo -e "${a}"')
expected=$( env -i bash --posix -c 'a=2; echo -e "${a}"')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 80: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 80: Non Valide $NEUTRE"
fi

#TEST 81
echo -e "$BLEU TEST81 $NEUTRE // embrace_variable_with_multiple_change"
res=$( env -i $SRCBIN -c 'a=2;a=4;a=8; echo -e "${a}"')
expected=$( env -i bash --posix -c 'a=2;a=4;a=8; echo -e "${a}"')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 81: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 81: Non Valide $NEUTRE"
fi

#TEST 82
echo -e "$BLEU TEST82 $NEUTRE // complex_embrace_variable_with_multiple_change"
res=$( env -i $SRCBIN -c 'a="toto tata"; a="4";a='\n'; echo -e "${a}"')
expected=$( env -i bash --posix -c 'a="toto tata"; a="4";a='\n'; echo -e "${a}"')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 82: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 82: Non Valide $NEUTRE"
fi

#TEST 83
echo -e "$BLEU TEST83 $NEUTRE // multiple_embrace_variable"
res=$( env -i $SRCBIN -c 'a="toto"; b="454";echo -e "${a}${b}"')
expected=$( env -i bash --posix -c 'a="toto"; b="454";echo -e "${a}${b}"')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 83: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 83: Non Valide $NEUTRE"
fi

#TEST 84
echo -e "$BLEU TEST84 $NEUTRE // set_variable_in_another_variable"
res=$( env -i $SRCBIN -c 'a="123 toto"; b="$a";echo -e "$b"')
expected=$( env -i bash --posix -c 'a="123 toto"; b="$a";echo -e "$b"')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 84: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 84: Non Valide $NEUTRE"
fi

#TEST 85
echo -e "$BLEU TEST85 $NEUTRE // expansion_error1"
res=$( env -i $SRCBIN -c 'echo -e "$="')
expected=$( env -i bash --posix -c 'echo -e "$="')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 85: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 85: Non Valide $NEUTRE"
fi


##TEST 86
#echo -e "$BLEU TEST86 $NEUTRE // expansion_error2"
#res=$( env -i $SRCBIN -c 'echo -e "${we^}"')
#expected=$( env -i bash --posix -c 'echo -e "${we^}"')
#if [ "$res" = "$expected" ]; then
#    echo -e "$VERT Test 86: Valide $NEUTRE"
#else
#    echo -e "$ROUGE Test 86: Non Valide $NEUTRE"
#fi

#TEST 87
echo -e "$BLEU TEST87 $NEUTRE // redir end fail > "
res=$( env -i $SRCBIN -c "echo toto >")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 87: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 87: Non Valide $NEUTRE"
fi

#TEST 88
echo -e "$BLEU TEST88 $NEUTRE // redir end fail >| "
res=$( env -i $SRCBIN -c "echo toto >|")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 88: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 88: Non Valide $NEUTRE"
fi
#TEST 89
echo -e "$BLEU TEST89 $NEUTRE // redir end fail >> "
res=$( env -i $SRCBIN -c "echo toto >>")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 89: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 89: Non Valide $NEUTRE"
fi


#TEST 90
echo -e "$BLEU TEST90 $NEUTRE // redir end fail >& "
res=$( env -i $SRCBIN -c "echo toto >&")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 90: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 90: Non Valide $NEUTRE"
fi


#TEST 91
echo -e "$BLEU TEST91 $NEUTRE // redir end fail <& "
res=$( env -i $SRCBIN -c "echo toto <&")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 91: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 91: Non Valide $NEUTRE"
fi

#TEST 92
echo -e "$BLEU TEST92 $NEUTRE // redir end fail <> "
res=$( env -i $SRCBIN -c "echo toto <>")
expected=""
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 92: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 92: Non Valide $NEUTRE"
fi

# TEST 93
echo -e "$BLEU TEST 93 $NEUTRE // simple redir stdout  >"
echo toto > ref
env -i $SRCBIN -c "echo toto > res"

res=$(cat res)
expected=$(cat ref)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 93: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 93: Non Valide $NEUTRE"
fi

# TEST 94
echo -e "$BLEU TEST 94 $NEUTRE // simple redir stderr  >"
echa toto > ref
env -i $SRCBIN -c "echa toto > res"

res=$(cat res)
expected=$(cat ref)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 94: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 94: Non Valide $NEUTRE"
fi

# TEST 95
echo -e "$BLEU TEST 94 $NEUTRE // simple redir file <"
echo toto tata > ref

res=$(env -i $SRCBIN -c "cat < ref")
expected=$(cat ref)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 95: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 95: Non Valide $NEUTRE"
fi


# TEST 96
echo -e "$BLEU TEST 96 $NEUTRE // multiple redir stdout  >"
echo toto > ref1 > ref2 > ref3
env -i $SRCBIN -c "echo toto > res1 > res2 > res3"

res=$(cat res1; cat res2 ; cat res3)
expected=$(cat ref1;cat ref2;cat ref3)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 96: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 96: Non Valide $NEUTRE"
fi


# TEST 97
echo -e "$BLEU TEST 97 $NEUTRE // redir mix > and < "
echo toto > input

res=$(env -i $SRCBIN -c "cat > res < input")
expected=$(cat > ref < input)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 97: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 97: Non Valide $NEUTRE"
fi


# TEST 98
echo -e "$BLEU TEST 98 $NEUTRE // redir simple >& "

res=$(env -i $SRCBIN -c "k 2>&1")
expected=$(echo 42sh: k: command not found)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 98: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 98: Non Valide $NEUTRE"
fi


# TEST 99
echo -e "$BLEU TEST 99 $NEUTRE // redir simple <& "

res=$(env -i $SRCBIN -c "k 1<&2")
expected=$(echo 42sh: k: command not found)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 99: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 99: Non Valide $NEUTRE"
fi

# TEST 100
echo -e "$BLEU TEST 100 $NEUTRE // redir simple <> "


res=$(env -i $SRCBIN -c "echo toto <> res;cat res")
expected=$(echo toto <> ref;cat ref)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 100: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 100: Non Valide $NEUTRE"
fi

# TEST 101
echo -e "$BLEU TEST 101 $NEUTRE // script loger "

echo echa > script
echo echo toto > script
echo echa > script
res=$(env -i $SRCBIN script)
expected=$(env -i bash --posix script)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 101: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 101: Non Valide $NEUTRE"
fi

#TEST 102
echo -e "$BLEU Test 102 $NEUTRE // successed_exit"
res=$(env -i $SRCBIN -c "echo toto; exit")
expected=$(env -i bash --posix -c "echo toto;exit")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 102: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 102: Non Valide $NEUTRE"
fi

#TEST 103
echo -e "$BLEU Test 103 $NEUTRE // failed_exit"
res=$(env -i $SRCBIN -c "echskd; exit")
expected=$(env -i bash --posix -c "echskd;exit")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 103: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 103: Non Valide $NEUTRE"
fi

#TEST 104
echo -e "$BLEU Test 104 $NEUTRE // exit_with_arguments"
res=$(env -i $SRCBIN -c "echo toto; exit 7")
expected=$(env -i bash --posix -c "echo toto;exit 7")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 104: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 104: Non Valide $NEUTRE"
fi

#TEST 105
echo -e "$BLEU Test 105 $NEUTRE // cd"
res=$(env -i $SRCBIN -c "cd; echo $PWD; echo $OLDPWD")
expected=$( env -i bash --posix -c "cd; echo $PWD; echo $OLDPWD")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 105: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 105: Non Valide $NEUTRE"
fi

#TEST 106
echo -e "$BLEU Test 106 $NEUTRE // cd_toto"
mkdir toto
res=$(env -i $SRCBIN -c "cd toto; echo $PWD; echo $OLDPWD")
expected=$( env -i bash --posix -c "cd toto; echo $PWD; echo $OLDPWD")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 105: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 105: Non Valide $NEUTRE"
fi

#TEST 106
#echo -e "$BLEU Test 106 $NEUTRE // cd_-"
#mkdir toto
#res=$(env -i $SRCBIN -c "cd toto; cd -;echo $PWD; echo $OLDPWD")
#expected=$( env -i bash --posix -c "cd toto; cd -; echo $PWD; echo $OLDPWD")
#if [ "$res" -eq "$expected" ]; then
#    echo -e "$VERT Test 106: Valide $NEUTRE"
#else
#    echo -e "$ROUGE Test 106: Non Valide $NEUTRE"
#fi

# TEST 107
echo -e "$BLEU TEST 107 $NEUTRE // dot"
echo toto > file.txt
chmod 777 file.txt

res=$(env -i $SRCBIN -c ". file.txt" )
expected=$( env -i bash --posix -c ". file.txt")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 107: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 107: Non Valide $NEUTRE"
fi

#TEST 108
echo -e "$BLEU Test 108 $NEUTRE // unset"
res=$(env -i $SRCBIN -c "a=2; echo $a; unset a; echo $a")
expected=$( env -i bash --posix -c "a=2; echo $a; unset a, echo $a")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 108: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 108: Non Valide $NEUTRE"
fi

rm -fr file.txt ref1 ref3 res1 res3 script.sh toto input ref ref2 res res2 script

#TEST 109
echo -e "$BLEU Test 109 $NEUTRE // Multiple pipe with command after"
res=$($SRCBIN -c " echo "Hello" | tr o a | rev | cut -c 2-5 ; echo yes")
expected=$(bash --posix -c " echo "Hello" | tr o a | rev | cut -c 2-5 ; echo yes")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 109: Valide $NEUTRE"
else
    echo -e  "$ROUGE Test 109: Non Valide $NEUTRE"
fi

#TEST 110
echo -e "$BLEU Test 110 $NEUTRE // pipe and redir 1"

$SRCBIN -c " echo "Hello" |  > res tr o a "
bash --posix -c " echo "Hello" |  > ref tr o a "

res=$(cat res)
expected=$(cat ref)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 110: Valide $NEUTRE"
else
    echo -e  "$ROUGE Test 110: Non Valide $NEUTRE"
fi

#TEST 111
echo -e "$BLEU Test 111 $NEUTRE // pipe and redir 2"

env -i $SRCBIN -c " echa 2>&1 | cat > res "

res=$(cat res)
expected="42sh: echa: command not found"
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 111: Valide $NEUTRE"
else
    echo -e  "$ROUGE Test 111: Non Valide $NEUTRE"
fi

#TEST 112
echo -e "$BLEU Test 112 $NEUTRE // export"
res=$(env -i $SRCBIN -c "export my_var=toto")
expected=$( env -i bash --posix -c "export my_var=toto")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 112: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 112: Non Valide $NEUTRE"
fi

#TEST 113
echo -e "$BLEU Test 113 $NEUTRE // export_bis"
res=$(env -i $SRCBIN -c "my_var=1234; export my_var")
expected=$( env -i bash --posix -c "my_var=1234; export my_var")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 113: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 113: Non Valide $NEUTRE"
fi

#TEST 114
echo -e "$BLEU Test 114 $NEUTRE // exit_as_arguments"
res=$(env -i $SRCBIN -c 'a=2; echo toto; exit $a')
expected=$(env -i bash --posix -c 'a=2; echo toto; exit $a')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 114: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 114: Non Valide $NEUTRE"
fi

#TEST 115
echo -e "$BLEU Test 115 $NEUTRE // variable_*"
res=$(env -i $SRCBIN -c 'echo $* toto titi tata')
expected=$(env -i bash --posix -c 'echo $* toto titi tata')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 115: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 115: Non Valide $NEUTRE"
fi

#TEST 116
echo -e "$BLEU Test 116 $NEUTRE // variable_?_1"
res=$(env -i $SRCBIN -c 'echo toto; echo $?')
expected=$(env -i bash --posix -c 'echo toto; echo $?')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 116: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 116: Non Valide $NEUTRE"
fi

#TEST 117
echo -e "$BLEU Test 117 $NEUTRE // variable_?_2"
res=$(env -i $SRCBIN -c 'false; echo $?')
expected=$(env -i bash --posix -c 'false; echo $?')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 117: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 117: Non Valide $NEUTRE"
fi

#TEST 118
echo -e "$BLEU Test 118 $NEUTRE // variable_?_8"
res=$(env -i $SRCBIN -c 'echa; echo $?')
expected=$(env -i bash --posix -c 'echa; echo $?')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 118: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 118: Non Valide $NEUTRE"
fi


#TEST 119
#echo -e "$BLEU Test 119 $NEUTRE // variable_$"
#res=$(env -i $SRCBIN -c 'echo $$')
#expected=$(env -i bash --posix -c 'echo $$')
#if [ "$res" = "$expected" ]; then
#    echo -e "$VERT Test 119: Valide $NEUTRE"
#else
#    echo -e "$ROUGE Test 119: Non Valide $NEUTRE"
#fi

#TEST 120
echo -e "$BLEU Test 120 $NEUTRE // variable_n_1"
res=$(env -i $SRCBIN -c 'echo $1' toto tata)
expected=$(env -i bash --posix -c 'echo $1' toto tata)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 120: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 120: Non Valide $NEUTRE"
fi

#TEST 121
echo -e "$BLEU Test 121 $NEUTRE // variable_n_2"
res=$(env -i $SRCBIN -c 'echo ${10}' toto tata 1 2 3 4 5 6 7 8 9)
expected=$(env -i bash --posix -c 'echo ${10}' toto tata 1 2 3 4 5 6 7 8 9)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 121: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 121: Non Valide $NEUTRE"
fi

#TEST 122
echo -e "$BLEU Test 122 $NEUTRE // variable_#"
res=$(env -i $SRCBIN -c 'echo $#' toto tata 1 2 3 4 5 6 7 8 9)
expected=$(env -i bash --posix -c 'echo $#' toto tata 1 2 3 4 5 6 7 8 9)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 122: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 122: Non Valide $NEUTRE"
fi

#TEST 123
echo -e "$BLEU Test 123 $NEUTRE // variable_#"
res=$(env -i $SRCBIN -c 'echo $#' toto tata 1 2 3 4 5 6 7 8 9)
expected=$(env -i bash --posix -c 'echo $#' toto tata 1 2 3 4 5 6 7 8 9)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 122: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 122: Non Valide $NEUTRE"
fi

#TEST 124
echo -e "$BLEU Test 124 $NEUTRE // variable_UID"
res=$(env -i $SRCBIN -c 'echo $UID')
expected=$(env -i bash --posix -c 'echo $UID')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 124: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 124: Non Valide $NEUTRE"
fi

#TEST 125
echo -e "$BLEU Test 125 $NEUTRE // variable_PWD"
res=$(env -i $SRCBIN -c 'echo $PWD')
expected=$(env -i bash --posix -c 'echo $PWD')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 125: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 125: Non Valide $NEUTRE"
fi

#TEST 126
echo -e "$BLEU Test 126 $NEUTRE // variable_OLDPWD"
res=$(env -i $SRCBIN -c 'echo $OLDPWD')
expected=$(env -i bash --posix -c 'echo $OLDPWD')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 126: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 126: Non Valide $NEUTRE"
fi

#TEST 127
echo -e "$BLEU Test 127 $NEUTRE // unset_bad_option"
res=$(env -i $SRCBIN -c 'a=2; unset -x a')
expected=$(env -i bash --posix -c 'a=2; unset -x a')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 127: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 127: Non Valide $NEUTRE"
fi

#TEST 128
echo -e "$BLEU Test 128 $NEUTRE // unset_multiple_variable"
res=$(env -i $SRCBIN -c 'a="before unset"; b=3; echo $a; unset {a,b}; echo $a')
expected=$(env -i bash --posix -c 'a="before unset"; b=3; echo $a; unset {a,b}; echo $a')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 128: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 128: Non Valide $NEUTRE"
fi

#TEST 129
echo -e "$BLEU Test 129 $NEUTRE // unset_multiple_variable_with_bad_var"
res=$(env -i $SRCBIN -c 'a="before unset"; b=3; echo $a; unset {toto,a,b}; echo $a')
expected=$(env -i bash --posix -c 'a="before unset"; b=3; echo $a; unset {toto,a,b}; echo $a')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 129: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 129: Non Valide $NEUTRE"
fi

#TEST 130
echo -e "$BLEU Test 130 $NEUTRE // cd_without_env"
res=$(env -i $SRCBIN -c 'cd src; cd builtins; cd -')
expected=$(env -i bash --posix -c 'cd src; cd builtins; cd -')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 130: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 130: Non Valide $NEUTRE"
fi

#TEST 131
echo -e "$BLEU Test 131 $NEUTRE // cd_without_env_2"
res=$(env -i $SRCBIN -c 'cd -')
expected=$(env -i bash --posix -c 'cd -')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 131: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 131: Non Valide $NEUTRE"
fi

#TEST 132
echo -e "$BLEU Test 132 $NEUTRE // cd_without_env_3"
res=$(env -i $SRCBIN -c 'cd')
expected=$(env -i bash --posix -c 'cd')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 132: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 132: Non Valide $NEUTRE"
fi

#TEST 133
echo -e "$BLEU Test 133 $NEUTRE // while"
res=$(env -i $SRCBIN -c "while echa; do ff; done;")
expected=$(env -i bash --posix -c "while echa; do ff; done;")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 133: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 133: Non Valide $NEUTRE"
fi

#TEST 134
echo -e "$BLEU Test 134 $NEUTRE // until"
res=$(env -i $SRCBIN -c "until true; do false; done;")
expected=$(env -i bash --posix -c "until true; do false; done;")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 134: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 134: Non Valide $NEUTRE"
fi

#TEST 135
echo -e "$BLEU TEST135 $NEUTRE // redir end >> "
res=$( env -i $SRCBIN -c "echo toto >> toto.txt")
rm -fr toto.txt
expected=$(env -i bash --posix -c "echo toto >> toto.txt")
rm -fr toto.txt
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 135: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 135: Non Valide $NEUTRE"
fi

#TEST 136
echo -e "$BLEU Test 136 $NEUTRE // while_redir_file"
res=$($SRCBIN -c "while echo yes; false; do echo yes; done > toto; cat toto;")

expected=$(bash --posix -c "while echo yes; false; do echo yes; done > tata; cat tata;")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 136: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 136: Non Valide $NEUTRE"
fi
rm -fr toto tata

#TEST 137
echo -e "$BLEU Test 137 $NEUTRE // until_redir_file"
res=$($SRCBIN -c "until echo yes; true; do echo yes; done > toto; cat toto;")

expected=$(bash --posix -c "until echo yes; true; do echo yes; done > tata; cat tata;")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 137: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 137: Non Valide $NEUTRE"
fi
rm -fr toto tata

#TEST 138
echo -e "$BLEU Test 138 $NEUTRE // if_redir_file"
res=$($SRCBIN -c "if echo yes; then echo yes; fi > toto; cat toto;")

expected=$(bash --posix -c "if echo yes; then echo yes; fi > tata; cat tata;")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 138: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 138: Non Valide $NEUTRE"
fi
rm -fr toto tata

#TEST 139
echo -e "$BLEU Test 139 $NEUTRE // while"
res=$($SRCBIN -c " { echo a; echo b; } > toto; cat toto;")

expected=$(bash --posix -c "{ echo a; echo b; } > tata; cat tata;")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 139: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 139: Non Valide $NEUTRE"
fi
rm -fr toto tata

#TEST 140
echo -e "$BLEU Test 140 $NEUTRE // empty_redir_file"
res=$($SRCBIN -c " > toto; cat -e  toto;")

expected=$(bash --posix -c "> tata; cat -e tata;")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 140: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 140: Non Valide $NEUTRE"
fi
rm -fr toto tata

#TEST 141
echo -e "$BLEU Test 141 $NEUTRE // for"
res=$(env -i $SRCBIN -c 'for i in 1 2 3 4 5; do echo $i; done')
expected=$(env -i bash --posix -c 'for i in 1 2 3 4 5; do echo $i; done')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 141: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 141: Non Valide $NEUTRE"
fi

#TEST 142
echo -e "$BLEU Test 142 $NEUTRE // empty_double_redir_file"
res=$($SRCBIN -c " > toto; cat -e  toto;")

expected=$(bash --posix -c " >> tata; cat -e tata;")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 142: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 142: Non Valide $NEUTRE"
fi
rm -fr toto tata

#TEST 143
echo -e "$BLEU Test 143 $NEUTRE // if_double_redir_file"
res=$($SRCBIN -c "if echo yes; then echo yes; fi >> toto; cat toto;")

expected=$(bash --posix -c "if echo yes; then echo yes; fi >> tata; cat tata;")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 143: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 143: Non Valide $NEUTRE"
fi
rm -fr toto tata

#TEST 144
echo -e "$BLEU Test 144 $NEUTRE // command_block"
res=$($SRCBIN -c "{ echo a; echo b; } | tr b h")

expected=$(bash --posix -c "{ echo a; echo b; } | tr b h")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 144: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 144: Non Valide $NEUTRE"
fi

#TEST 145
echo '
foo () {
    bar () {
        echo foobar
    }
}
foo
bar
' > file.txt
echo -e "$BLEU Test 145 $NEUTRE // function_in_function"
res=$(env -i $SRCBIN file.txt)

expected=$(env -i bash --posix file.txt)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 146: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 146: Non Valide $NEUTRE"
fi
rm -rf file.txt

#TEST 146
echo '
display_message() {
    for cpt in 1 2 3 4 5; do
        echo "iter $cpt"
        if [ $cpt -eq 3 ]; then
            echo "3rd iter!"
        fi
    done
    echo "finished."
}
display_message
' > file.txt
echo -e "$BLEU Test 146 $NEUTRE // function_with_for"
res=$(env -i $SRCBIN file.txt)
expected=$(env -i bash --posix file.txt)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 146: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 146: Non Valide $NEUTRE"
fi
rm -rf file.txt

#TEST 147
echo '
Hello () {
   echo "Hello World $1 $@"
}
Hello toto titi
' > file.txt
echo -e "$BLEU Test 147 $NEUTRE // function_with_arguments"
res=$(env -i $SRCBIN file.txt)
expected=$(env -i bash --posix file.txt)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 147: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 147: Non Valide $NEUTRE"
fi
rm -rf file.txt

# TEST 148
echo -e "$BLEU TEST148 $NEUTRE"
res=$(env -i $SRCBIN -c 'echo -n -e -x -n -e bad option')
expected=$(env -i bash --posix -c 'echo -n -e -x -n -e bad option')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 148: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 148: Non Valide $NEUTRE"
fi

#TEST 149
echo -e "$BLEU Test 149 $NEUTRE // subshell"
res=$($SRCBIN -c "a=sh; (a=42; echo -n $a); echo $a")
expected=$(bash --posix -c "a=sh; (a=42; echo -n $a);echo $a")
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 149: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 149: Non Valide $NEUTRE"
fi

#TEST 150
echo -e "$BLEU Test 150 $NEUTRE // subshell_2"
res=$($SRCBIN -c 'a=sh; ( a="42\t"; echo -e $a ); echo $a')
expected=$(bash --posix -c 'a=sh; (a="42\t"; echo -e $a); echo $a') 
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 150: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 150: Non Valide $NEUTRE"
fi

#TEST 151
echo -e "$BLEU Test 151 $NEUTRE // command substitution"
res=$($SRCBIN -c 'echo Hello $(str="world"; echo $str)')
expected=$(bash --posix -c 'echo Hello $(str="world"; echo $str)')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 151: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 151: Non Valide $NEUTRE"
fi
#TEST 152
echo -e "$BLEU Test 152 $NEUTRE // function_in_if"
echo 'check_parameters(){
    if [ true ]
    then
         return 1
    else
         return 0
    fi
}
if [ check_parameters ];
then
    echo "Congratulations"
fi' > file.txt
res=$(env -i $SRCBIN file.txt)
expected=$(env -i bash --posix file.txt)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 152: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 152: Non Valide $NEUTRE"
fi
rm -rf file.txt

#TEST 153
echo -e "$BLEU Test 153 $NEUTRE // malveillance_function"
res=$(env -i $SRCBIN toto.txt; echo $?)
expected=$(env -i bash --posix toto.txt; echo $?)
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 153: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 153: Non Valide $NEUTRE"
fi
rm -rf file.txt

#TEST 154
#echo -e "$BLEU Test 154 $NEUTRE // recursive_function"
#echo '
#rec() {
#  n=$1
#  if [ $n -eq 0 ]; then
#    echo "end"
#  else
#    echo "begin"
#    rec 0
#  fi
#}
#rec 42
#' > file.txt
#res=$(env -i $SRCBIN file.txt)
#expected=$(env -i bash --posix file.txt)
#if [ "$res" = "$expected" ]; then
#    echo -e "$VERT Test 154: Valide $NEUTRE"
#else
#    echo -e "$ROUGE Test 154: Non Valide $NEUTRE"
#fi
#rm -rf file.txt

#TEST 155
#echo -e "$BLEU Test 155 $NEUTRE // bad_function"
#echo '
#( rec () {
#  n=$1
#  if [ $n -eq 0 ]; then
#    echo "end"
#  else
#    echo "begin"
#    rec 0
#  fi
#})
#rec 42
#' > file.txt
#res=$(env -i $SRCBIN file.txt)
#expected=$(env -i bash --posix file.txt)
#if [ "$res" = "$expected" ]; then
#    echo -e "$VERT Test 155: Valide $NEUTRE"
#else
#    echo -e "$ROUGE Test 155: Non Valide $NEUTRE"
#fi
#rm -rf file.txt

#TEST 156
echo -e "$BLEU Test 156 $NEUTRE // command_substitution_with_quote"
res=$($SRCBIN -c 'echo Hello $(str="world"; echo 'toto'$str)')
expected=$(bash --posix -c 'echo Hello $(str="world"; echo 'toto'$str)')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 156: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 156: Non Valide $NEUTRE"
fi

#TEST 157
echo -e "$BLEU Test 157 $NEUTRE // command_substitution_with_quote"
res=$($SRCBIN -c 'echo $(a="/bin/echo /bin/echo toto"; echo -e $a)')
expected=$(bash --posix -c 'echo $(a="/bin/echo /bin/echo toto"; echo -e $a)')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 157: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 157: Non Valide $NEUTRE"
fi

#TEST 157
echo -e "$BLEU Test 158 $NEUTRE // command_substitution_with_quote"
res=$($SRCBIN -c 'echo $)')
expected=$(bash --posix -c 'echo $)')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 157: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 157: Non Valide $NEUTRE"
fi

#TEST 158
echo -e "$BLEU Test 158 $NEUTRE // rec_command_substitution"
res=$($SRCBIN -c 'echo $(echo $(echo $(echo very recursive)))')
expected=$(bash --posix -c  'echo $(echo $(echo $(echo very recursive)))')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 158: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 158: Non Valide $NEUTRE"
fi

#TEST 159
echo -e "$BLEU Test 158 $NEUTRE // func_in_command_substitution"
res=$($SRCBIN -c 'echo $(
Hello () {
   echo "Hello World $1 $@"
}
Hello toto titi)')
expected=$(bash --posix -c 'echo $(
Hello () {
   echo "Hello World $1 $@"
}
Hello toto titi)')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 159: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 159: Non Valide $NEUTRE"
fi

#TEST 160
echo -e "$BLEU Test 160 $NEUTRE // unset_multiple_variable_2"
res=$(env -i $SRCBIN -c 'a="before unset"; b=3; echo $a; unset a b; echo $a')
expected=$(env -i bash --posix -c 'a="before unset"; b=3; echo $a; unset a b; echo $a')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 160: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 160: Non Valide $NEUTRE"
fi

#TEST 161
echo -e "$BLEU Test 161 $NEUTRE // command_substitution_:|"
res=$($SRCBIN -c 'echo $(echo :| echo toto)')
expected=$(bash --posix -c 'echo $(echo :| echo toto)')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 161: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 161: Non Valide $NEUTRE"
fi

#TEST 162
echo -e "$BLEU Test 162 $NEUTRE // !"
res=$($SRCBIN -c '{ echo 1 Hello World!$;}')
expected=$(bash --posix -c '{ echo 1 Hello World!$;}')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 162: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 162: Non Valide $NEUTRE"
fi

#TEST 163
echo -e "$BLEU Test 163 $NEUTRE // ambiguity_command_substitution"
res=$($SRCBIN -c 'echo $(a=\); echo $a)')
expected=$(bash --posix -c 'echo $(a=\); echo $a)')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 163: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 163: Non Valide $NEUTRE"
fi

#TEST 164
echo -e "$BLEU Test 164 $NEUTRE // backquotes_command_substitution"
res=$($SRCBIN -c 'echo $(a=`echo toto`; echo $a)') 
expected=$(bash --posix -c 'echo $(a=`echo toto`; echo $a)')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 164: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 164: Non Valide $NEUTRE"
fi

#TEST 165
echo -e "$BLEU Test 165 $NEUTRE // backquotes_command_substitution_2"
res=$($SRCBIN -c 'echo $(a=backqu`echo o`te`echo s`; echo $a)') 
expected=$(bash --posix -c 'echo $(a=backqu`echo o`te`/echo s`; echo $a)') 
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 165: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 165: Non Valide $NEUTRE"
fi

#TEST 166
echo -e "$BLEU Test 166 $NEUTRE // embedded_backquotes_command_substitution"
res=$($SRCBIN -c 'echo $(a="`echo Pierre` et `echo Timothee`"; echo $a)')
expected=$($SRCBIN -c 'echo $(a="`echo Pierre` et `echo Timothee`"; echo $a)')
if [ "$res" = "$expected" ]; then
    echo -e "$VERT Test 166: Valide $NEUTRE"
else
    echo -e "$ROUGE Test 166: Non Valide $NEUTRE"
fi
