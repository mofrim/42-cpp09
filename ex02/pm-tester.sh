#!/usr/bin/env bash

function maketest() {
	tmpInput=$(mktemp)
	echo $@ | sed 's/ /\n/g' | sort -n > $tmpInput
	tmpPmerge=$(mktemp)
	PmergeOneLine="$(./PmergeMe $@ | grep "After:" | sed -e 's/After: //')"
	echo $PmergeOneLine | sed 's/ /\n/g' > $tmpPmerge

	test_success=1

	echo "------------------"
	echo ">>> diff:"
	if ! diff -q $tmpPmerge $tmpInput > /dev/null; then
		diff $tmpPmerge $tmpInput
		test_success=0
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
	if [ $test_success -eq 0 ]; then
		echo -e "\e[31mKO: test_failed\e[0m"
		exit 1
	else
		echo -e "\e[32mOK: test_success\e[0m"
	fi
}

# maketest 7 1 5 2 3 4
# maketest 8 41 26 5 24 14 12 6 33 21 9
# maketest 64 82 59 66 32 85 95 23 81 89 50 38 100
maketest 860 3425 4068 2783 633 383 1146 4347 4090 3890 1468 1604 2679 361 472 4369 4952 180 179 2858 2646 2042 3521 1644 1635 455 2436 1551 1959 2528 718 1065 463 1616 4544 3199 3157 4698 4315 2508 1052 4976 424 4057 1009 2431 976 4800 3435 2387 4743 3881 1701 3138 2881 3795 870 1406 2962 2361 635 174 1493 4614 3524 4059 4954 212 2036 2126 1900 623 4571 3430 2462 2920 1443 2283 2947 246 1015 4584 512 89 3585 2346 1692 2184 2475 1734 203 2076 2922 2422 493 256 4203 2301 1047 1181 922 2274 3957 868 1755 4938 2622 2196 3696 2035 4654 2995 3212 3692 587 2377 1193 1652 3526 1618 520 3827 2146 4140 1006 4916 3928 371 4753 2306 2592 1834 272 4597 1958 1194 741 3999 4256 1752 1426 3233 1995 4427 812 1221 1668 359 3256 345 1023 2021 925 744 1210 2951 3542 697 3272 826 1336 4076 29 4892 3012 4061 158 4805 1903 677 2870 1929 3151 1856 4766 3589 1715 595 4833 2074 4142 4955 2275 3715 1811 3552 3507 2345 4996 435 189 1022 2317 3359 2665 44 2800 504 2287 1472

# maketest `shuf -i 1-300 -n 200 | tr "\n" " "`

