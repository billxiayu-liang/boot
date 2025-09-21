cmd_drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./de21x/de21x_feat.o := /home/bill/PERFORCE/H136_SDK/out/toolchain/riscv64-linux-x86_64-20200528/bin/riscv64-unknown-linux-gnu-gcc -Wp,-MD,drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./de21x/.de21x_feat.o.d  -nostdinc -isystem /home/bill/PERFORCE/H136_SDK/out/toolchain/riscv64-linux-x86_64-20200528/bin/../lib/gcc/riscv64-unknown-linux-gnu/8.1.0/include -Iinclude   -I./arch/riscv/include -include ./include/linux/kconfig.h -I./include/openssl -D__KERNEL__ -D__UBOOT__ -Wall -Wstrict-prototypes -Wno-format-security -fno-builtin -ffreestanding -std=gnu11 -Werror -fshort-wchar -Os -fno-stack-protector -fno-delete-null-pointer-checks -fmacro-prefix-map=./= -g -fstack-usage -Wno-format-nonliteral -Werror=date-time -DDE_VERSION_V21X -ffixed-gp -fpic -fno-common -gdwarf-2 -ffunction-sections -fdata-sections -pipe -march=rv64imacxthead -mabi=lp64 -mcmodel=medlow    -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(de21x_feat)"  -D"KBUILD_MODNAME=KBUILD_STR(de21x_feat)" -c -o drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./de21x/de21x_feat.o drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./de21x/de21x_feat.c

source_drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./de21x/de21x_feat.o := drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./de21x/de21x_feat.c

deps_drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./de21x/de21x_feat.o := \
    $(wildcard include/config/arch/sun55iw6.h) \
    $(wildcard include/config/mach/sun251iw1.h) \
  drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./de21x/de_feat.h \
    $(wildcard include/config/aw/disp2/support/smbl.h) \
    $(wildcard include/config/aw/iommu.h) \
  include/linux/types.h \
    $(wildcard include/config/uid16.h) \
    $(wildcard include/config/use/stdint.h) \
  include/linux/posix_types.h \
  include/linux/stddef.h \
  arch/riscv/include/asm/posix_types.h \
  arch/riscv/include/asm/types.h \
    $(wildcard include/config/arch/rv64i.h) \
  include/asm-generic/int-ll64.h \
  /home/bill/PERFORCE/H136_SDK/out/toolchain/riscv64-linux-x86_64-20200528/lib/gcc/riscv64-unknown-linux-gnu/8.1.0/include/stddef.h \
  /home/bill/PERFORCE/H136_SDK/out/toolchain/riscv64-linux-x86_64-20200528/lib/gcc/riscv64-unknown-linux-gnu/8.1.0/include/stdbool.h \

drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./de21x/de21x_feat.o: $(deps_drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./de21x/de21x_feat.o)

$(deps_drivers/video/sunxi/disp2/disp/de/lowlevel_v21x/./de21x/de21x_feat.o):
