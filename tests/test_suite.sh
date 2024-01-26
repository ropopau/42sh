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



#TEST 38
echo "$BLEU TEST38 $NEUTRE // and 1"
res=$( $SRCBIN -c "echo toto && echo tata")
expected=$(echo toto && echo tata)
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 38: Valide $NEUTRE"
else
    echo "$ROUGE Test 38: Non Valide $NEUTRE"
fi


#TEST 39
echo "$BLEU TEST39 $NEUTRE // and 2"
res=$( $SRCBIN -c "false && echo tata")
expected=$(false && echo tata)
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 39: Valide $NEUTRE"
else
    echo "$ROUGE Test 39: Non Valide $NEUTRE"
fi


#TEST 40
echo "$BLEU TEST40 $NEUTRE // and 3"
res=$( $SRCBIN -c "echa && echo tata")
expected=$(echa && echo tata)
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 40: Valide $NEUTRE"
else
    echo "$ROUGE Test 40: Non Valide $NEUTRE"
fi



#TEST 41
echo "$BLEU TEST41 $NEUTRE // or 1"
res=$( $SRCBIN -c "echo toto || echo tata")
expected=$(echo toto || echo tata)
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 41: Valide $NEUTRE"
else
    echo "$ROUGE Test 41: Non Valide $NEUTRE"
fi


#TEST 42
echo "$BLEU TEST42 $NEUTRE // or 2"
res=$( $SRCBIN -c "false || echo tata")
expected=$(false || echo tata)
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 42: Valide $NEUTRE"
else
    echo "$ROUGE Test 42: Non Valide $NEUTRE"
fi


#TEST 43
echo "$BLEU TEST43 $NEUTRE // or 3"
res=$( $SRCBIN -c "echa || echo tata")
expected=$(echa || echo tata)
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 43: Valide $NEUTRE"
else
    echo "$ROUGE Test 43: Non Valide $NEUTRE"
fi


#TEST 44
echo "$BLEU TEST44 $NEUTRE // bad and and"
res=$( $SRCBIN -c "echo toto && && echo tata ")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 44: Valide $NEUTRE"
else
    echo "$ROUGE Test 44: Non Valide $NEUTRE"
fi


#TEST 45
echo "$BLEU TEST45 $NEUTRE // bad begin and"
res=$( $SRCBIN -c " && echo tata ")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 45: Valide $NEUTRE"
else
    echo "$ROUGE Test 45: Non Valide $NEUTRE"
fi


#TEST 46
echo "$BLEU TEST46 $NEUTRE // bad end and"
res=$( $SRCBIN -c " echo toto &&  ")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 46: Valide $NEUTRE"
else
    echo "$ROUGE Test 46: Non Valide $NEUTRE"
fi



#TEST 47
echo "$BLEU TEST47 $NEUTRE // bad or or"
res=$( $SRCBIN -c "echo toto || || echo tata ")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 47: Valide $NEUTRE"
else
    echo "$ROUGE Test 47: Non Valide $NEUTRE"
fi


#TEST 48
echo "$BLEU TEST48 $NEUTRE // bad begin or"
res=$( $SRCBIN -c " || echo tata ")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 48: Valide $NEUTRE"
else
    echo "$ROUGE Test 48: Non Valide $NEUTRE"
fi


#TEST 49
echo "$BLEU TEST49 $NEUTRE // bad end or"
res=$( $SRCBIN -c " echo toto ||  ")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 49: Valide $NEUTRE"
else
    echo "$ROUGE Test 49: Non Valide $NEUTRE"
fi


#TEST 50
echo "$BLEU TEST50 $NEUTRE // bad or pipe"
res=$( $SRCBIN -c " echo toto ||  | echo tata")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 50: Valide $NEUTRE"
else
    echo "$ROUGE Test 50: Non Valide $NEUTRE"
fi

#TEST 51
echo "$BLEU TEST51 $NEUTRE // bad or semi colomn"
res=$( $SRCBIN -c " echo toto || ; echo tata")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 51: Valide $NEUTRE"
else
    echo "$ROUGE Test 51: Non Valide $NEUTRE"
fi


#test 52
echo "$bleu test52 $neutre // bad begin pipe"
res=$( $SRCBIN -c " | cat")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$vert test 52: valide $neutre"
else
    echo "$rouge test 52: non valide $neutre"
fi

#TEST 53
echo "$BLEU TEST53 $NEUTRE // bad end pipe"
res=$( $SRCBIN -c " echo toto |")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 53: Valide $NEUTRE"
else
    echo "$ROUGE Test 53: Non Valide $NEUTRE"
fi

#TEST 54
echo "$BLEU TEST54 $NEUTRE // bad triple pipe"
res=$( $SRCBIN -c " echo toto | | | cat")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 54: Valide $NEUTRE"
else
    echo "$ROUGE Test 54: Non Valide $NEUTRE"
fi


#TEST 55
echo "$BLEU TEST55 $NEUTRE // bad_until_no_body"
res=$( $SRCBIN -c " until true ; do ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 55: Valide $NEUTRE"
else
    echo "$ROUGE Test 55: Non Valide $NEUTRE"
fi

#TEST 56
echo "$BLEU TEST56 $NEUTRE // bad_until_no_condition"
res=$( $SRCBIN -c " until ; do echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 56: Valide $NEUTRE"
else
    echo "$ROUGE Test 56: Non Valide $NEUTRE"
fi


#TEST 57
echo "$BLEU TEST57 $NEUTRE // bad_until_no_do"
res=$( $SRCBIN -c " until ;  echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 57: Valide $NEUTRE"
else
    echo "$ROUGE Test 57: Non Valide $NEUTRE"
fi

#TEST 58
echo "$BLEU TEST58 $NEUTRE // bad_until_no_done"
res=$( $SRCBIN -c " until ; do echo yes ;")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 58: Valide $NEUTRE"
else
    echo "$ROUGE Test 58: Non Valide $NEUTRE"
fi

#TEST 59
echo "$BLEU TEST59 $NEUTRE // bad_until_no_second_separator"
res=$( $SRCBIN -c " until ; do echo yes  done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 59: Valide $NEUTRE"
else
    echo "$ROUGE Test 59: Non Valide $NEUTRE"
fi


#TEST 60
echo "$BLEU TEST60 $NEUTRE // bad_until_no_separator"
res=$( $SRCBIN -c " until do echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 60: Valide $NEUTRE"
else
    echo "$ROUGE Test 60: Non Valide $NEUTRE"
fi

#TEST 61
echo "$BLEU TEST61 $NEUTRE // bad_while_no_body"
res=$( $SRCBIN -c " while true ; do ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 61: Valide $NEUTRE"
else
    echo "$ROUGE Test 61: Non Valide $NEUTRE"
fi

#TEST 62
echo "$BLEU TEST62 $NEUTRE // bad_while_no_condition"
res=$( $SRCBIN -c " while ; do echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 62: Valide $NEUTRE"
else
    echo "$ROUGE Test 62: Non Valide $NEUTRE"
fi


#TEST 63
echo "$BLEU TEST63 $NEUTRE // bad_while_no_do"
res=$( $SRCBIN -c " while ;  echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 63: Valide $NEUTRE"
else
    echo "$ROUGE Test 63: Non Valide $NEUTRE"
fi

#TEST 64
echo "$BLEU TEST64 $NEUTRE // bad_while_no_done"
res=$( $SRCBIN -c " while ; do echo yes ;")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 64: Valide $NEUTRE"
else
    echo "$ROUGE Test 64: Non Valide $NEUTRE"
fi

#TEST 65
echo "$BLEU TEST65 $NEUTRE // bad_while_no_second_separator"
res=$( $SRCBIN -c " while ; do echo yes  done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 65: Valide $NEUTRE"
else
    echo "$ROUGE Test 65: Non Valide $NEUTRE"
fi


#TEST 66
echo "$BLEU TEST66 $NEUTRE // bad_while_no_separator"
res=$( $SRCBIN -c " while do echo yes ; done")
expected=""
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 66: Valide $NEUTRE"
else
    echo "$ROUGE Test 66: Non Valide $NEUTRE"
fi

#TEST 67
echo "$BLEU TEST67 $NEUTRE // quoted"
res=$( $SRCBIN -c " echo 'yes'")
expected="yes"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 67: Valide $NEUTRE"
else
    echo "$ROUGE Test 67: Non Valide $NEUTRE"
fi


#TEST 68
echo "$BLEU TEST68 $NEUTRE // quoted_2"
res=$( $SRCBIN -c " 'echo' 'yes'")
expected="yes"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 68: Valide $NEUTRE"
else
    echo "$ROUGE Test 68: Non Valide $NEUTRE"
fi

#TEST 69
echo "$BLEU TEST69 $NEUTRE // single_quote_in_double_quote"
res=$( $SRCBIN -c "echo "'t'oto"")
expected="toto"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 69: Valide $NEUTRE"
else
    echo "$ROUGE Test 69: Non Valide $NEUTRE"
fi

#TEST 70
echo "$BLEU TEST70 $NEUTRE // multiple_backslash"
res=$( $SRCBIN -c "echo "\toto\ttatat\\\\\eee"")
expected='totottatat\eee'
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 70: Valide $NEUTRE"
else
    echo "$ROUGE Test 70: Non Valide $NEUTRE"
fi


#TEST 71
echo "$BLEU TEST71 $NEUTRE // quote_variable"
res=$( $SRCBIN -c 'a=2 ;echo ''$a''')
expected="2"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 71: Valide $NEUTRE"
else
    echo "$ROUGE Test 71: Non Valide $NEUTRE"
fi

#TEST 72
echo "$BLEU TEST72 $NEUTRE // quote_variable_2"
res=$( $SRCBIN -c echo '$a')
expected="$a"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 72: Valide $NEUTRE"
else
    echo "$ROUGE Test 72: Non Valide $NEUTRE"
fi

#TEST 73
echo "$BLEU TEST73 $NEUTRE // double_quote_variable"
res=$( $SRCBIN -c 'a=2; echo "$a"')
expected="2"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 73: Valide $NEUTRE"
else
    echo "$ROUGE Test 73: Non Valide $NEUTRE"
fi


#TEST 74
echo "$BLEU TEST75 $NEUTRE // double_quote_with_backslash_variable"
res=$( $SRCBIN -c 'a=2; echo "$a\n"')
expected="2\\n"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 74: Valide $NEUTRE"
else
    echo "$ROUGE Test 74: Non Valide $NEUTRE"
fi

#TEST 75
echo "$BLEU TEST75 $NEUTRE // backslash_variable"
res=$( $SRCBIN -c 'a=2; echo $a\n')
expected="2n"
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 75: Valide $NEUTRE"
else
    echo "$ROUGE Test 75: Non Valide $NEUTRE"
fi

#TEST 76
echo "$BLEU TEST76 $NEUTRE // quote_backslash_variable"
res=$( $SRCBIN -c 'a=2; echo '$a\n'')
expected='n'
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 76: Valide $NEUTRE"
else
    echo "$ROUGE Test 76: Non Valide $NEUTRE"
fi


#TEST 77
echo "$BLEU TEST77 $NEUTRE // complex_echo_variable"
res=$( $SRCBIN -c 'a="2 foo"; echo $a\n')
expected='2 foon'
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 77: Valide $NEUTRE"
else
    echo "$ROUGE Test 77: Non Valide $NEUTRE"
fi

#TEST 78
echo "$BLEU TEST78 $NEUTRE // complex_echo_variable_2"
res=$( $SRCBIN -c 'a="2 \nf\too"; echo "$a\""\n')
expected='2 \nf\too"n'
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 78: Valide $NEUTRE"
else
    echo "$ROUGE Test 78: Non Valide $NEUTRE"
fi

#TEST 79
echo "$BLEU TEST79 $NEUTRE // complex_echo_variable_3"
res=$( $SRCBIN -c 'a="2 \nf\too"; echo "\$a\""\n')
expected='$a"n'
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 79: Valide $NEUTRE"
else
    echo "$ROUGE Test 79: Non Valide $NEUTRE"
fi

#TEST 80
echo "$BLEU TEST80 $NEUTRE // simple_embrace_variable"
res=$( $SRCBIN -c 'a=2; echo "${a}"')
expected='2'
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 80: Valide $NEUTRE"
else
    echo "$ROUGE Test 80: Non Valide $NEUTRE"
fi

#TEST 81
echo "$BLEU TEST81 $NEUTRE // embrace_variable_with_multiple_change"
res=$( $SRCBIN -c 'a=2;a=4;a=8; echo "${a}"')
expected='8'
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 81: Valide $NEUTRE"
else
    echo "$ROUGE Test 81: Non Valide $NEUTRE"
fi

#TEST 82
echo "$BLEU TEST82 $NEUTRE // complex_embrace_variable_with_multiple_change"
res=$( $SRCBIN -c 'a="toto tata"; a="4";a='\n'; echo "${a}"')
expected='n'
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 82: Valide $NEUTRE"
else
    echo "$ROUGE Test 82: Non Valide $NEUTRE"
fi

#TEST 83
echo "$BLEU TEST83 $NEUTRE // multiple_embrace_variable"
res=$( $SRCBIN -c 'a="toto"; b="454";echo "${a}${b}"')
expected='toto454'
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 83: Valide $NEUTRE"
else
    echo "$ROUGE Test 83: Non Valide $NEUTRE"
fi

#TEST 84
echo "$BLEU TEST84 $NEUTRE // set_variable_in_another_variable"
res=$( $SRCBIN -c 'a="123 toto"; b="$a";echo "$b"')
expected='123 toto'
if [ "$res" = "$expected" ]; then
    echo "$VERT Test 84: Valide $NEUTRE"
else
    echo "$ROUGE Test 84: Non Valide $NEUTRE"
fi
