@tool
extends Node

###################
# EU OR US ONLY!  #
# pal up to v3.0E #
###################

# First line:
# aaaaaaaaaaaaaaaa|bbbbbbbbbbbbbbbb
# 0123456789ABCDEF|0123456789ABCDEF

# Second line:
# aaaaaaaaaaaaaaaa|bbbbbbbbbbbbbbbb|cccccc
# 0123456789ABCDEF|0123456789ABCDEF|012345

# 24 bytes sync, header
# 2048 bytes user data
# 280 bytes EDC/ECC

@export_tool_button("Generate", "AssetLib") var action = Execute
@export_global_file var binFilePath:String
@export_global_file var tmdFilePath:String
@export var doTest:bool = true
@export_global_file var TEST_LEGIT_GAME_PATH:String

var sector := 4
const sectorSize := 2352
const sectorDataSize := 2048
const dataOffset := 24
const tmdFileMaxSize := 6 * 2048 + 632

func Execute()->void:
	sector = 4
	if doTest:
		var testGame = FileAccess.open(TEST_LEGIT_GAME_PATH, FileAccess.READ)
		if !testGame:
			push_error("unable to open test game file!")
			return
		testGame.seek(sector * sectorSize + dataOffset)
		var testfile = FileAccess.open("test_lisence_out.txt", FileAccess.WRITE)
		for _i in range(sectorDataSize):
			testfile.store_8(testGame.get_8())
		testfile.close()
		
		sector = 5
		var tmdTestfile = FileAccess.open("test_tmd_out.tmd", FileAccess.WRITE)
		testGame.seek(sector * sectorSize + dataOffset)
		for _i in range(6):
			for _j in range(sectorDataSize):
				tmdTestfile.store_8(testGame.get_8())
			sector += 1
			testGame.seek(sector * sectorSize + dataOffset)
		for _j in range(632):
			tmdTestfile.store_8(testGame.get_8())
		tmdTestfile.close()
	
		print("test succesfull")
	
	#######################################################
	sector = 4
	var binFile = FileAccess.open(binFilePath, FileAccess.READ_WRITE)
	if !binFile:
		push_error("unable to open bin file!")
		return
	binFile.seek(sector * sectorSize + dataOffset)
	# line 1 - 32 bytes
	# "          Licensed  by          "
	var license1 := "LIIGAN TORAKAT"
	if license1.length() > 32:
		print("ERROR: line 1 is over 32 characters!")
		return
	license1 = license1.rpad(32, " ")
	# line 2 - 38 bytes
	# "Sony Computer Entertainment Euro pe "
	var license2 := "   havisvat jumbolle KooKoo:lle"
	if license2.length() > 38:
		print("ERROR: line 2 is over 38 characters!")
		return
	license2 = license2.rpad(38, " ")
	binFile.store_string(license1)
	binFile.store_string(license2)
	for _i in 1978:
		binFile.store_8(0)
	
	sector = 5
	binFile.seek(sector * sectorSize + dataOffset)
	var tmdFile = FileAccess.open(tmdFilePath, FileAccess.READ)
	if !tmdFile:
		push_error("unable to open tmd file!")
		return
	var tmdSize = tmdFile.get_length()
	if tmdSize > tmdFileMaxSize:
		push_error("TMD file is too big!")
		return
	for _i in range(6):
		for _j in range(sectorDataSize):
			binFile.store_8(tmdFile.get_8())
		sector += 1
		binFile.seek(sector * sectorSize + dataOffset)
	for _i in range(632):
		binFile.store_8(tmdFile.get_8())
	for _i in range(1416):
		binFile.store_8(0xFF)
	
	tmdFile.close()
	binFile.close()
	print("Succesfully patched .bin!")
