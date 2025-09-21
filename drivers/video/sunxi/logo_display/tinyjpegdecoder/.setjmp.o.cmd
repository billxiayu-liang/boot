cmd_drivers/video/sunxi/logo_display/tinyjpegdecoder/setjmp.o := /home/bill/PERFORCE/H136_SDK/out/toolchain/riscv64-linux-x86_64-20200528/bin/riscv64-unknown-linux-gnu-gcc -Wp,-MD,drivers/video/sunxi/logo_display/tinyjpegdecoder/.setjmp.o.d  -nostdinc -isystem /home/bill/PERFORCE/H136_SDK/out/toolchain/riscv64-linux-x86_64-20200528/bin/../lib/gcc/riscv64-unknown-linux-gnu/8.1.0/include -Iinclude   -I./arch/riscv/include -include ./include/linux/kconfig.h -I./include/openssl -D__KERNEL__ -D__UBOOT__ -D__ASSEMBLY__ -g -ffixed-gp -fpic -fno-common -gdwarf-2 -ffunction-sections -fdata-sections -pipe -march=rv64imacxthead -mabi=lp64 -mcmodel=medlow   -c -o drivers/video/sunxi/logo_display/tinyjpegdecoder/setjmp.o drivers/video/sunxi/logo_display/tinyjpegdecoder/setjmp.S

source_drivers/video/sunxi/logo_display/tinyjpegdecoder/setjmp.o := drivers/video/sunxi/logo_display/tinyjpegdecoder/setjmp.S

deps_drivers/video/sunxi/logo_display/tinyjpegdecoder/setjmp.o := \
  drivers/video/sunxi/logo_display/tinyjpegdecoder/asm.h \

drivers/video/sunxi/logo_display/tinyjpegdecoder/setjmp.o: $(deps_drivers/video/sunxi/logo_display/tinyjpegdecoder/setjmp.o)

$(deps_drivers/video/sunxi/logo_display/tinyjpegdecoder/setjmp.o):
