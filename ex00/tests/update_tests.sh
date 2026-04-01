#!/usr/bin/env bash

# ---------------------------------------------------------------------------- #
# -------------------=[ m0fr1m's awesome update_tests.sh ]=------------------- #
# ---------------------------------------------------------------------------- #

# this expands a glob of nothing into empty string.
shopt -s nullglob
set -euo pipefail

# -------------------------=[ configurable things ]=------------------------- #

TESTSCPPDIR=tests_cpp_dir
PROJ_MAKEFILE="../Makefile"
TEST_MAIN="test-main.cpp"
TEST_HDR="tests.hpp"

# -------------------------------=[ the rest ]=------------------------------- #

if [[ ! -e TESTSCPPDIR || ! -d TESTSCPPDIR ]]; then
	echo "TESTSCPPDIR dir not found!"
	exit 1
fi

tf_func=""
tf_fun_arr=()
tmpf="$(mktemp)"

for tf in TESTSCPPDIR/*; do
	tf_func="$(basename -s .cpp $tf)"
	echo -e "\t\t$(basename $tf) \\" >> $tmpf
	echo "test found: $tf_func"
	tf_fun_arr+=("$tf_func")
done

# populating test_main.cpp:
echo "#include \"test-utils.hpp\"" > $TEST_MAIN
if [ $? -ne 0 ]; then
	echo "error writing to test_main.cpp"
	exit 1
fi

echo "#include \"tests.hpp\"" >> $TEST_MAIN
echo "int main()" >> $TEST_MAIN

echo "{" >> $TEST_MAIN
for func in ${tf_fun_arr[@]}; do
	echo -e "\tprint_test_file_header(\"$func\");" >> $TEST_MAIN
	echo -e "\t$func();" >> $TEST_MAIN
done
echo "}" >> $TEST_MAIN

# populating tests.hpp:

echo "#ifndef TESTS_HPP" > $TEST_HDR
if [ $? -ne 0 ]; then
	echo "error writing to tests.hpp"
	exit 1
fi
echo "#define TESTS_HPP" >> $TEST_HDR

for func in ${tf_fun_arr[@]}; do
	echo -e "void $func();" >> $TEST_HDR
done
echo "#endif" >> $TEST_HDR

# testing makefile

cp Makefile.base Makefile
sed -i "/test-utils\.cpp/r $tmpf" Makefile
sed -i 's/test-utils\.cpp/test-utils\.cpp \\/g' Makefile
last_file="$(cat $tmpf | tail -n 1 | sed 's/\\//')"
last_file_double_bs="$(cat $tmpf | tail -n 1 | sed 's/\\/\\\\/')"
sed -i "s/$last_file_double_bs/$last_file/" Makefile
rm -f $tmpf

# fill in all srcs and headers we currently have available in our proj

cpp_files=$(ls -x -w 0 ../src)
wsrv_srcs=$(echo "WSRV_SRCS = $cpp_files" | sed 's/main.cpp//')
hpp_files=$(ls -x -w 0 ../inc)
wsrv_hdrs=$(echo "WSRV_HDRS = $cpp_files")
sed -i "s/WSRV_SRCS_HERE/$wsrv_srcs/" Makefile
sed -i "s/WSRV_HDRS_HERE/$wsrv_hdrs/" Makefile
