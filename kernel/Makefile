CROSS_COMPILE := x86_64-elf-
CC := $(CROSS_COMPILE)gcc
CXX := $(CROSS_COMPILE)g++
LD := $(CROSS_COMPILE)ld
ASM := nasm
MKDIR := mkdir -p
RM := rm -rf

ASMFLAGS := -f elf64 -Iinclude
CFLAGS := \
	-c \
	-MMD -MP \
	-W -Wall -Wextra \
	-std=gnu99 -pedantic-errors \
	-g3 -Og \
	-fno-exceptions -fno-rtti \
	-ffreestanding -fno-stack-protector -fno-stack-check -fno-lto -fno-pie -fno-pic -nostdlib -mno-red-zone -mno-80387 -mno-mmx -mno-sse -mno-sse2 -mno-3dnow -mabi=sysv -mcmodel=kernel -march=x86-64 -m64 \
	-Iinclude -I../limine-protocol/include \
	-DCONFIG_ARCH_AMD64 \
	-DCONFIG_AMD64_BOOTSTRAP_LIMINE \
	-DCONFIG_MAX_CORE_COUNT=1
CXXFLAGS := \
	-c \
	-MMD -MP \
	-W -Wall -Wextra \
	-std=gnu++20 -pedantic-errors \
	-g3 -Og \
	-fno-exceptions -fno-rtti \
	-ffreestanding -fno-stack-protector -fno-stack-check -fno-lto -fno-pie -fno-pic -nostdlib -mno-red-zone -mno-80387 -mno-mmx -mno-sse -mno-sse2 -mno-3dnow -mabi=sysv -mcmodel=kernel -march=x86-64 -m64 \
	-Iinclude -I../limine-protocol/include \
	-DCONFIG_ARCH_AMD64 \
	-DCONFIG_AMD64_BOOTSTRAP_LIMINE \
	-DCONFIG_MAX_CORE_COUNT=1

LDFLAGS := \
	-nostdlib -static -m elf_x86_64 \
	-z max-page-size=0x1000 \
	-T kernel.ld \

ARCH := amd64
CRTI_SRC := src/arch/$(ARCH)/crti.asm
CRTI_OBJ := obj/arch/$(ARCH)/crti.asm.o
CRTN_SRC := src/arch/$(ARCH)/crtn.asm
CRTN_OBJ := obj/arch/$(ARCH)/crtn.asm.o
CRTBEGIN_OBJ := $(shell $(CXX) $(CXXFLAGS) -print-file-name=crtbegin.o)
CRTEND_OBJ := $(shell $(CXX) $(CXXFLAGS) -print-file-name=crtend.o)

SOURCES_C := $(shell find src -name '*.c')
SOURCES_CXX := $(shell find src -name '*.cpp')
SOURCES_ASM := $(shell find src -name '*.asm' ! -path $(CRTI_SRC) ! -path $(CRTN_SRC))
OBJECTS_C := $(SOURCES_C:src/%.c=obj/%.c.o)
OBJECTS_CXX := $(SOURCES_CXX:src/%.cpp=obj/%.cpp.o)
OBJECTS_ASM := $(SOURCES_ASM:src/%.asm=obj/%.asm.o)
OBJECTS := $(OBJECTS_C) $(OBJECTS_CXX) $(OBJECTS_ASM)
DEPENDENCIES_C := $(OBJECTS_C:obj/%.c.o=obj/%.c.d)
DEPENDENCIES_CXX := $(OBJECTS_CXX:obj/%.cpp.o=obj/%.cpp.d)
DEPENDENCIES_ASM := $(OBJECTS_ASM:obj/%.asm.o=obj/%.asm.d)
DEPENDENCIES := $(DEPENDENCIES_C) $(DEPENDENCIES_CXX) $(DEPENDENCIES_ASM)

all: bin/kernel.elf

bin/kernel.elf: $(OBJECTS) $(CRTI_OBJ) $(CRTN_OBJ) $(CRTBEGIN_OBJ) $(CRTEND_OBJ)
	if [ ! -d $(dir $@) ]; then \
		$(MKDIR) $(dir $@); \
	fi
	$(LD) $(LDFLAGS) -o $@ $(CRTI_OBJ) $(CRTBEGIN_OBJ) $(OBJECTS) $(CRTEND_OBJ) $(CRTN_OBJ)

obj/%.c.o: src/%.c
	if [ ! -d $(dir $@) ]; then \
		$(MKDIR) $(dir $@); \
	fi
	$(CC) $(CFLAGS) -o $@ $<

obj/%.cpp.o: src/%.cpp
	if [ ! -d $(dir $@) ]; then \
		$(MKDIR) $(dir $@); \
	fi
	$(CXX) $(CXXFLAGS) -o $@ $<

obj/%.asm.o: src/%.asm
	if [ ! -d $(dir $@) ]; then \
		$(MKDIR) $(dir $@); \
	fi
	$(ASM) $(ASMFLAGS) -o $@ $<

clean:
	$(RM) bin obj $(CRTI_OBJ) $(CRTN_OBJ)

.PHONY: all clean

-include $(DEPENDENCIES)
