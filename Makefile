FW = ../Recomp-Framework
PYTHON ?= $(HOME)/recomp-venv/bin/python3
GAME_EXE = orig.exe
APP_NAME = BLRevive
GAME_SRC = src/game.c
BUNDLE_ID = com.bmbowdish.blrevive-recomp
MODULE_DIR ?= /Volumes/T1Drive/SteamLibrary/steamapps/common/blacklightretribution/Binaries/Win32
MODULES = libogg.dll@0x20000000 libvorbis.dll@0x20100000 libvorbisfile.dll@0x20300000 libeay32.dll@0x20400000 ssleay32.dll@0x20600000 PhysXLoader.dll@0x20700000 PhysXCore.dll@0x20800000 PhysXCooking.dll@0x20c00000
# Direct3D 9 on Metal only (src/game.c selects it): no DXVK or KosmicKrisp to build
D3D9_BACKEND = metal
MAKEFLAGS += -j$(shell sysctl -n hw.ncpu)
include $(FW)/win32/win32.mk
