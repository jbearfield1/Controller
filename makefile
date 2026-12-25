TOOLCHAIN_ROOT = 

SRC_DIR = src/
INC_DIR = inc/
BUILD_DIR = build/
OBJ_DIR = .build/
ELF_TARGET = $(OBJ_DIR)main.elf
TARGET = $(BUILD_DIR)main.bin

CC = $(TOOLCHAIN_ROOT)arm-none-eabi-gcc
DB = $(TOOLCHAIN_ROOT)arm-none-eabi-gdb
OBJCOPY = $(TOOLCHAIN_ROOT)arm-none-eabi-objcopy

SRC_FILES = $(wildcard $(SRC_DIR)*.c) $(wildcard $(SRC_DIR)*/*.c)
ASM_FILES = $(wildcard $(SRC_DIR)*.s) $(wildcard $(SRC_DIR)*/*.s)
LD_SCRIPT = $(SRC_DIR)device/stm32l452re.ld

INCLUDES = -I$(INC_DIR)
CFLAGS = -g3 -Os -ffunction-sections -fdata-sections -mcpu=cortex-m4 -mthumb
CFLAGS += $(INCLUDES)
LFLAGS = -T$(LD_SCRIPT) -nostartfiles -nostdlib -Wl,--gc-sections -Wl,-Map=$(OBJ_DIR)main.map

CXX_OBJS = $(patsubst $(SRC_DIR)%.c,$(OBJ_DIR)%.o,$(SRC_FILES))
ASM_OBJS = $(patsubst $(SRC_DIR)%.s,$(OBJ_DIR)%.o,$(ASM_FILES))
ALL_OBJS = $(ASM_OBJS) $(CXX_OBJS)
DEPENDS = $(patsubst $(SRC_DIR)%.c,$(OBJ_DIR)%.d,$(SRC_FILES))

.PHONY: all clean gdb-server_openocd gdb-client

all: $(TARGET)

-include $(DEPENDS)

# compile
$(CXX_OBJS): $(OBJ_DIR)%.o: $(SRC_DIR)%.c
$(ASM_OBJS): $(OBJ_DIR)%.o: $(SRC_DIR)%.s
$(ALL_OBJS):
	@echo "[CC] $@"
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# link
$(ELF_TARGET): $(ALL_OBJS)
	@echo "[LD] $@"
	@$(CC) $(CFLAGS) $(LFLAGS) $(ALL_OBJS) -o $@

# binary
$(TARGET): $(ELF_TARGET)
	@echo "Generating binary"
	@mkdir -p $(dir $@)
	@$(OBJCOPY) -O binary $< $@

# flash
flash: $(TARGET)
	@st-flash --reset write $< 0x08000000

# clean
clean:
	@rm -rf .build build/*

# debugging
gdb-server_openocd:
	openocd -f ./openocd.cfg
gdb-client: $(TARGET)
	$(DB) $(ELF_TARGET)

# info command
# TODO: format this better
help:
	@echo "all: compile the source code into a binary file"
	@echo "flash: upload the binary to a connected board"
	@echo "clean: remove all intermediate and target build files"
	@echo "gdb-server_openocd: launch an OpenOCD server for debugging the connected board"
	@echo "gdb-client: open GDB to debug the program"
	@echo "help: display this message"
