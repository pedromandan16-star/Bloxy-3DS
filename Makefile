ifeq ($(strip $(DEVKITARM)),)
$(error "Define DEVKITARM: instala devkitPro y usa su terminal")
endif

include $(DEVKITARM)/3ds_rules

TARGET     := bloques3ds
APP_TITLE  := Bloxy 3DS
APP_DESC   := Juego de bloques (prueba)
APP_AUTHOR := Tu nombre

SRC := $(wildcard source/*.c)
OBJ := $(SRC:.c=.o)

LIBDIRS := $(PORTLIBS) $(CTRULIB)
ARCH    := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS  := -g -Wall -O2 -mword-relocations -ffunction-sections $(ARCH) -D__3DS__ \
    $(foreach dir,$(LIBDIRS),-I$(dir)/include)
LDFLAGS := -specs=3dsx.specs -g $(ARCH) $(foreach dir,$(LIBDIRS),-L$(dir)/lib)
LIBS    := -lcitro2d -lcitro3d -lctru -lm

.PHONY: all cia clean
all: $(TARGET).3dsx
cia: $(TARGET).cia

$(TARGET).elf: $(OBJ)
	$(CC) $(LDFLAGS) $(OBJ) $(LIBS) -o $@

$(TARGET).smdh: Makefile
	smdhtool --create "$(APP_TITLE)" "$(APP_DESC)" "$(APP_AUTHOR)" $(CTRULIB)/default_icon.png $@

$(TARGET).3dsx: $(TARGET).elf $(TARGET).smdh
	3dsxtool $< $@ --smdh=$(TARGET).smdh

# --- CIA (necesita bannertool y makerom en el PATH; ver README) ---
cia/banner.bnr: cia/banner.png cia/audio.wav
	bannertool makebanner -i cia/banner.png -a cia/audio.wav -o $@

cia/icon.icn: cia/icon.png Makefile
	bannertool makesmdh -s "$(APP_TITLE)" -l "$(APP_DESC)" -p "$(APP_AUTHOR)" -i cia/icon.png -o $@

$(TARGET).cia: $(TARGET).elf cia/app.rsf cia/banner.bnr cia/icon.icn
	makerom -f cia -o $@ -target t -exefslogo -elf $(TARGET).elf -rsf cia/app.rsf -icon cia/icon.icn -banner cia/banner.bnr -ver 1

clean:
	rm -f $(OBJ) $(TARGET).elf $(TARGET).smdh $(TARGET).3dsx $(TARGET).cia cia/banner.bnr cia/icon.icn
