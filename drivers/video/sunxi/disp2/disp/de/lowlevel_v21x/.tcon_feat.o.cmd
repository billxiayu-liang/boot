cmd_drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./tcon_feat.o := /home/bill/PERFORCE/H136_SDK/out/toolchain/riscv64-linux-x86_64-20200528/bin/riscv64-unknown-linux-gnu-gcc -Wp,-MD,drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./.tcon_feat.o.d  -nostdinc -isystem /home/bill/PERFORCE/H136_SDK/out/toolchain/riscv64-linux-x86_64-20200528/bin/../lib/gcc/riscv64-unknown-linux-gnu/8.1.0/include -Iinclude   -I./arch/riscv/include -include ./include/linux/kconfig.h -I./include/openssl -D__KERNEL__ -D__UBOOT__ -Wall -Wstrict-prototypes -Wno-format-security -fno-builtin -ffreestanding -std=gnu11 -Werror -fshort-wchar -Os -fno-stack-protector -fno-delete-null-pointer-checks -fmacro-prefix-map=./= -g -fstack-usage -Wno-format-nonliteral -Werror=date-time -DDE_VERSION_V21X -ffixed-gp -fpic -fno-common -gdwarf-2 -ffunction-sections -fdata-sections -pipe -march=rv64imacxthead -mabi=lp64 -mcmodel=medlow    -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(tcon_feat)"  -D"KBUILD_MODNAME=KBUILD_STR(tcon_feat)" -c -o drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./tcon_feat.o drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./tcon_feat.c

source_drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./tcon_feat.o := drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./tcon_feat.c

deps_drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./tcon_feat.o := \
    $(wildcard include/config/arch/sun55iw6.h) \
    $(wildcard include/config/mach/sun251iw1.h) \
  drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./tcon_feat.h \

drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./tcon_feat.o: $(deps_drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./tcon_feat.o)

$(deps_drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./tcon_feat.o):
