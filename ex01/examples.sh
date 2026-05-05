#!/usr/bin/env bash

function rpnCalc() {
	echo "./RPN \"$1\""
	./RPN "$1";
	echo
}

if [ ! -e ./RPN ]; then
	echo ">>> RPN not found. Plz compile it first!"
	exit 1
fi

echo -e "\n\e[33m-----=[ Here we go... some nice RPN examples! ]=-----\e[0m\n"
rpnCalc "1 + 2"
rpnCalc "1 2 +"
rpnCalc "1 2 + 2 *"
rpnCalc "12+2*"
rpnCalc "122+*"
rpnCalc "1 2 2 + -"
rpnCalc "1 2 3 4 5  - + - +"
rpnCalc "12345-+-+"
rpnCalc "123456-+-+-"
rpnCalc "1234567-+-+-+"

echo -e "\n\e[33m-----=[ Last but not least from subject.pdf... ]=-----\e[0m\n"

rpnCalc "8 9 * 9 - 9 - 9 - 4 - 1 +"
rpnCalc "7 7 * 7 -"
rpnCalc "1 2 * 2 / 2 * 2 4 - +"
rpnCalc "(1 + 1)"
