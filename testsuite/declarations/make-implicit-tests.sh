function make_test()
{
	testname="$1"
	shift

	bas_typename="$1"
	bas_varname="$2"
	bas_varvalue="$3"
	cpp_typename="$4"
	cpp_varname="$5"
	cpp_varvalue="$6"
	
	testfn="$testname".test

	cat > "$testfn" <<EOF
' \$Test name "$bas_typename variables (implicit)"
' \$Test do-copile
' \$Test grep-cpp "$cpp_typename $cpp_varname"
' \$Test grep-cpp "$cpp_varname = $cpp_varvalue"
$bas_varname = $bas_varvalue
EOF
}

make_test 'implicit_byte.test'         '_BYTE'   'a%%' '1'  'BAS_BYTE' 'A_y' '1'
make_test 'implicit_int.test'          'INTEGER' 'a%'  '1'  'BAS_INT'  'A_i' '1'
make_test 'implicit_lng.test'          'LONG'    'a&'  '1'  'BAS_LNG'  'A_l' '1'
make_test 'implicit_sng.test'          'SINGLE'  'a!'  '1'  'BAS_SNG'  'A_z' '1'
make_test 'implicit_dbl.test'          'DOUBLE'  'a#'  '1'  'BAS_DBL'  'A_d' '1'
make_test 'implicit_str.test'          'STRING'  'a$'  '"test"'  'BAS_STR'  'A_s' '"test"'
make_test 'implicit_ubyte.test'        '_UNSIGNED _BYTE'   'a~%%' '1'  'BAS_UBYTE' 'A_Y' '1'
make_test 'implicit_uint.test'         '_UNSIGNED INTEGER' 'a~%'  '1'  'BAS_UINT'  'A_I' '1'
make_test 'implicit_ulng.test'         '_UNSIGNED LONG'    'a~&'  '1'  'BAS_ULONG' 'A_L' '1'
