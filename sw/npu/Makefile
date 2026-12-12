# Ubuntu package gcc-riscv64-unknown-elf. Command line can still override this.
RISCV_PREFIX ?= riscv64-unknown-elf-

OBJECTS  = main.o irq.o bootstrap.o mini_printf.o
CFLAGS   = -ffreestanding -fno-builtin -march=rv32imac_zicsr -mabi=ilp32
LDFLAGS  = -nostartfiles -nostdlib -Wl,--no-relax

VP       = ../../vp/build/bin/npu32-vp
VP_FLAGS = --intercept-syscalls --error-on-zero-traphandler=true

MRAM_IMAGE ?= runtime-out/runtime_case.mram.bin
ifneq ($(wildcard $(MRAM_IMAGE)),)
VP_FLAGS += --mram-image $(MRAM_IMAGE) --mram-image-size $(shell stat -c%s "$(MRAM_IMAGE)")
endif

include ../Makefile.common
