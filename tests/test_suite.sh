#!/bin/sh

SRCBIN='./../src/42sh'

ROUGE='\033[0;31m'
VERT='\033[0;32m'
JAUNE='\033[0;33m'
BLEU='\033[0;34m'
NEUTRE='\033[0m'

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

# TEST 2
echo -e "$BLEU TEST 2 $NEUTRE"
echo "echo Input as file" > script.sh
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
