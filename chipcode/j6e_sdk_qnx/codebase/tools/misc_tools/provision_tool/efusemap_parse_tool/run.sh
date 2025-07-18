EFUSEMAP_PATH=./efuse_map.bin
PARSE_TOOL=./efusemap_parse_tool

func_compile()
{
	echo "********clean*********"
	make clean
	echo "********$PARSE_TOOL compiling**********"
	make

	if [ ! -e "$PARSE_TOOL" ]; then
		echo "compile failed"
		exit
	fi

	echo "********$PARSE_TOOL compile successful**********"
}

func_efusemap_pack()
{
	rm -rf $EFUSEMAP_PATH
	$PARSE_TOOL
	if [ -e "$EFUSEMAP_PATH" ]; then
		python3.8 efusemap_pack.py $EFUSEMAP_PATH
	else
		echo "$EFUSEMAP_PATH not exist"
		exit
	fi
}

func_main()
{
	func_compile
	func_efusemap_pack
}

if [ -f "${PART_CRYPT_KEY_PATH}/efuse/efuse_keyregion.json" ];then
	cp ${PART_CRYPT_KEY_PATH}/efuse/efuse_keyregion.json ./
fi

if [ ! -f "efuse_keyregion.json" ];then
	echo "efuse_keyregion.json not exist !"
	exit 1
fi
func_main
