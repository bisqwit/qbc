function make_test()
{
	testname="$1"
	bas_typename="$2"
	bas_varname="$3"
	bas_suffix="$4"
	bas_varvalue="$5"
	cpp_typename="$6"
	cpp_varname="$7"
	cpp_varvalue="$8"

	testfn=implicit_"$testname".test

# Scalars

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (implicit)"
' \$Test do-compile
' \$Test grep-cpp "$cpp_typename $cpp_varname"
' \$Test grep-cpp "$cpp_varname = $cpp_varvalue"
${bas_varname}${bas_suffix} = $bas_varvalue
EOF
	
	testfn=explicit_"$testname".test
	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (explicit, type suffix)"
' \$Test do-compile
' \$Test grep-cpp "$cpp_typename $cpp_varname"
' \$Test grep-cpp "$cpp_varname = $cpp_varvalue"
DIM ${bas_varname}${bas_suffix}
${bas_varname}${bas_suffix} = $bas_varvalue
EOF

	testfn=explicit_"$testname"_as.test
	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (explicit, AS type)"
' \$Test do-compile
' \$Test grep-cpp "$cpp_typename $cpp_varname"
' \$Test grep-cpp "$cpp_varname = $cpp_varvalue"
DIM $bas_varname AS $bas_typename
${bas_varname} = $bas_varvalue
EOF

# Implicit arrays $STATIC

	for option_base in 0 1; do

	testfn=implicit_"$testname"_arr1_base$option_base"_static".test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (implicit 1-dimension static array, option base $option_base)"
' \$Test do-compile
' \$Test grep-cpp "$cpp_typename $cpp_varname\\\[$dim\\\]"
' \$Test grep-cpp "$cpp_varname\\\[3-$option_base\\\] = $cpp_varvalue"
'\$STATIC
OPTION BASE $option_base
${bas_varname}${bas_suffix}(3) = $bas_varvalue
EOF

	testfn=implicit_"$testname"_arr2_base$option_base"_static".test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (implicit 2-dimension static array, option base $option_base)"
' \$Test do-compile
' \$Test grep-cpp "$cpp_typename $cpp_varname\\\[$dim\\\]"
' \$Test grep-cpp "$cpp_varname\\\[3-$option_base\\\]\\\[5-$option_base\\\] = $cpp_varvalue"
'\$STATIC
OPTION BASE $option_base
${bas_varname}${bas_suffix}(3,5) = $bas_varvalue
EOF
	done
	
# Implicit arrays $DYNAMIC

	for option_base in 0 1; do

	testfn=implicit_"$testname"_arr1_base$option_base"_dynamic".test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (implicit 1-dimension dynamic array, option base $option_base)"
' \$Test do-compile
' \$Test grep-cpp "BAS_DYNARRAY<$cpp_typename,1> $cpp_varname($option_base,$dim)"
' \$Test grep-cpp "$cpp_varname.Index(0,0,3) = $cpp_varvalue"
'\$DYNAMIC
OPTION BASE $option_base
${bas_varname}${bas_suffix}(3) = $bas_varvalue
EOF

	testfn=implicit_"$testname"_arr2_base$option_base"_dynamic".test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (implicit 2-dimension dynamic array, option base $option_base)"
' \$Test do-compile
' \$Test grep-cpp "BAS_DYNARRAY<$cpp_typename,2> $cpp_varname($option_base,$dim, $option_base,$dim)"
' \$Test grep-cpp "$cpp_varname.Index(0,0,3,1,5) = $cpp_varvalue"
'\$DYNAMIC
OPTION BASE $option_base
${bas_varname}${bas_suffix}(3,5) = $bas_varvalue
EOF
	done

# Explicit arrays $STATIC

	for option_base in 0 1; do

	testfn=explicit_"$testname"_arr1_base$option_base"_static".test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (explicit 1-dimension static array, option base $option_base, type suffix)"
' \$Test do-compile
' \$Test grep-cpp "$cpp_typename $cpp_varname\\\[$dim\\\]"
' \$Test grep-cpp "$cpp_varname\\\[3-$option_base\\\] = $cpp_varvalue"
'\$STATIC
OPTION BASE $option_base
DIM ${bas_varname}${bas_suffix}(10)
${bas_varname}${bas_suffix}(3) = $bas_varvalue
EOF

	testfn=explicit_"$testname"_arr2_base$option_base"_static".test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (explicit 2-dimension static array, option base $option_base, type suffix)"
' \$Test do-compile
' \$Test grep-cpp "$cpp_typename $cpp_varname\\\[$dim\\\]"
' \$Test grep-cpp "$cpp_varname\\\[3-$option_base\\\]\\\[5-$option_base\\\] = $cpp_varvalue"
'\$STATIC
OPTION BASE $option_base
DIM ${bas_varname}${bas_suffix}(10,10)
${bas_varname}${bas_suffix}(3,5) = $bas_varvalue
EOF
	done
	
# Explicit arrays $DYNAMIC

	for option_base in 0 1; do

	testfn=explicit_"$testname"_arr1_base$option_base"_dynamic".test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (explicit 1-dimension dynamic array, option base $option_base, type suffix)"
' \$Test do-compile
' \$Test grep-cpp "BAS_DYNARRAY<$cpp_typename,1> $cpp_varname($option_base,$dim)"
' \$Test grep-cpp "$cpp_varname.Index(0,0,3) = $cpp_varvalue"
'\$DYNAMIC
OPTION BASE $option_base
DIM ${bas_varname}${bas_suffix}(10)
${bas_varname}${bas_suffix}(3) = $bas_varvalue
EOF

	testfn=explicit_"$testname"_arr2_base$option_base"_dynamic".test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (explicit 2-dimension dynamic array, option base $option_base, type suffix)"
' \$Test do-compile
' \$Test grep-cpp "BAS_DYNARRAY<$cpp_typename,2> $cpp_varname($option_base,$dim, $option_base,$dim)"
' \$Test grep-cpp "$cpp_varname.Index(0,0,3,1,5) = $cpp_varvalue"
'\$DYNAMIC
OPTION BASE $option_base
DIM ${bas_varname}${bas_suffix}(10,10)
${bas_varname}${bas_suffix}(3,5) = $bas_varvalue
EOF
	done

# Explicit arrays $STATIC

	for option_base in 0 1; do

	testfn=explicit_"$testname"_arr1_base$option_base"_static"_as.test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (explicit 1-dimension static array, option base $option_base, AS type)"
' \$Test do-compile
' \$Test grep-cpp "$cpp_typename $cpp_varname\\\[$dim\\\]"
' \$Test grep-cpp "$cpp_varname\\\[3-$option_base\\\] = $cpp_varvalue"
'\$STATIC
OPTION BASE $option_base
DIM ${bas_varname}(10) AS $bas_typename
${bas_varname}(3) = $bas_varvalue
EOF

	testfn=explicit_"$testname"_arr2_base$option_base"_static"_as.test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (explicit 2-dimension static array, option base $option_base, AS type)"
' \$Test do-compile
' \$Test grep-cpp "$cpp_typename $cpp_varname\\\[$dim\\\]"
' \$Test grep-cpp "$cpp_varname\\\[3-$option_base\\\]\\\[5-$option_base\\\] = $cpp_varvalue"
'\$STATIC
OPTION BASE $option_base
DIM ${bas_varname}(10,10) AS $bas_typename
${bas_varname}(3,5) = $bas_varvalue
EOF
	done
	
# Explicit arrays $DYNAMIC

	for option_base in 0 1; do

	testfn=explicit_"$testname"_arr1_base$option_base"_dynamic"_as.test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (explicit 1-dimension dynamic array, option base $option_base, AS type)"
' \$Test do-compile
' \$Test grep-cpp "BAS_DYNARRAY<$cpp_typename,1> $cpp_varname($option_base,$dim)"
' \$Test grep-cpp "$cpp_varname.Index(0,0,3) = $cpp_varvalue"
'\$DYNAMIC
OPTION BASE $option_base
DIM ${bas_varname}(10) AS $bas_typename
${bas_varname}(3) = $bas_varvalue
EOF

	testfn=explicit_"$testname"_arr2_base$option_base"_dynamic"_as.test
	dim=$((11-option_base))

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (explicit 2-dimension dynamic array, option base $option_base, AS type)"
' \$Test do-compile
' \$Test grep-cpp "BAS_DYNARRAY<$cpp_typename,2> $cpp_varname($option_base,$dim, $option_base,$dim)"
' \$Test grep-cpp "$cpp_varname.Index(0,0,3,1,5) = $cpp_varvalue"
'\$DYNAMIC
OPTION BASE $option_base
DIM ${bas_varname}(10,10) AS $bas_typename
${bas_varname}(3,5) = $bas_varvalue
EOF
	done

}

make_test 'byte'  '_BYTE'             'a' '%%'  '1'       'BAS_BYTE'  'A_y' '1'
make_test 'int'   'INTEGER'           'a' '%'   '1'       'BAS_INT'   'A_i' '1'
make_test 'lng'   'LONG'              'a' '&'   '1'       'BAS_LNG'   'A_l' '1'
make_test 'sng'   'SINGLE'            'a' '!'   '1'       'BAS_SNG'   'A_z' '1'
make_test 'dbl'   'DOUBLE'            'a' '#'   '1'       'BAS_DBL'   'A_d' '1'
make_test 'str'   'STRING'            'a' '$'   '"test"'  'BAS_STR'   'A_s' '"test"'
make_test 'ubyte' '_UNSIGNED _BYTE'   'a' '~%%' '1'       'BAS_UBYTE' 'A_Y' '1'
make_test 'uint'  '_UNSIGNED INTEGER' 'a' '~%'  '1'       'BAS_UINT'  'A_I' '1'
make_test 'ulng'  '_UNSIGNED LONG'    'a' '~&'  '1'       'BAS_ULONG' 'A_L' '1'

# TODO: _BIT, _UNSIGNED _BIT, user types
