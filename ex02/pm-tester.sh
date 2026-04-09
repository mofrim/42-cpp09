#!/usr/bin/env bash

tmpInput=$(mktemp)
echo $@ | sed 's/ /\n/g' | sort -n > $tmpInput
tmpPmerge=$(mktemp)
PmergeOneLine="$(./PmergeMe $@ | grep "After:" | sed -e 's/After: //')"
echo $PmergeOneLine | sed 's/ /\n/g' > $tmpPmerge

echo "------------------"
echo ">>> diff:"
if ! diff -q $tmpPmerge $tmpInput > /dev/null; then
	diff $tmpPmerge $tmpInput
else
	echo ">>> cool!"
fi
echo "------------------"
echo ">>> PmergeMe-Out:"
sed -z -i 's/\n/ /g' $tmpPmerge
cat $tmpPmerge
echo
echo "------------------"
echo ">>> Sort-Out:"
sed -z -i 's/\n/ /g' $tmpInput
cat $tmpInput
echo
echo "------------------"
rm $tmpPmerge
rm $tmpInput
