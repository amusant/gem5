# Archisec platform
This sub-folder contains template projects and working example for gem5. The example are focusing on ARM for the moment.
This folder can be placed in any gem5 folder to use its simulator has base for any of the example of the archisec platform.

# Application
Inside the application folder you can find 3 things :
* ``example`` : These are examples that woks on gem5 to demonstrate somethings (attack functionality ...). They are supposed to have a readme to explain how they work.
* ``template`` : These are template project you can use to build your own example. You should copy them directly inside the example folder to build your example, please don't modify them directly.
* ``lib`` (library) : These are the source codes that allow you to build library(static or dynamic) for the template/example. If the template you are developing needs a consequent amount of codes to works, you should consider making a library that will be shared by all the examples that will be built upon your template.


# Configs
The common configs are stored inside the ``common/configs``.

# Systems
The system folder ``common/system/``  contains *disk images*, *binaries files* and other things that have in common that they are needed to set up a *system* and that are downloaded.
The sub-folder corresponding to the architecture(``common/system/arm``, ``common/system/riscv``, ...)you are using should be added to the M5_PATH. 
This subfolder will be called the "*architecture specific system folder*", "*system folder corresponding to your architecture*" or alike.
## Building bootloaders
>Boot loader can be built by using make inside the ``gem5/system/arm/bootloader/arm64``.
You need ``aarch64-gnu-linux-gcc`` to build it.
You should then copy the bootloader binaries (``boot_v2.arm64``, ``boot_emm.arm64``, ``boot.arm64``5) inside a ``common/system/arm`` sub-folder that must be called ``binaries`` (you may need to create such folder).
## Disks
>Disk files should be inside a ``disk`` sub-folder inside the system folder corresponding to the architecture you are using.
You can download disk images from this [page](https://www.gem5.org/documentation/general_docs/fullsystem/guest_binaries) on the gem5 website. 

## Linux kernel
>You can download directly from its original repository (``https://git.kernel.org/pub/scm/inux/kernel/git/torvalds/linux.git``) or from the gem5 repository (``https://gem5.googlesource.com/arm/linux``), you can them make the kernel using : 

    make ARCH=arm64 CROSS_COMPILE=aarch64-none-elf- gem5_defconfig
    make ARCH=arm64 CROSS_COMPILE=aarch64-none-elf- -j4
>or

    make ARCH=arm64 CROSS_COMPILE=aarch64-none-elf- oldconfig
    make ARCH=arm64 CROSS_COMPILE=aarch64-none-elf- -j4
    
>This will build a ``vmlinux`` binary that should be copied to the ``system/arm/binaries``.

## System folder inside examples and templates
>Any folder that is added to the ``M5_PATH`` should have the binaries, disk image and boot-script files stored inside the right folder, if you want to gem5 to automatically find them :
>* kernel, dtb and bootloaders go inside a ``binaries`` sub-folder
>* disk images go inside a ``disks`` sub-folder
>* boot scripts go inside a ``boot`` sub-folder


# Classical dependencies for ARM
They are classical dependencies for building a ARM binary and a ARM system.
## Compiler
>You can find ARM compiler on this [page](https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-a/downloads) of ARM website
## Images
>You can find disk images on this [page](https://www.gem5.org/documentation/general_docs/fullsystem/guest_binaries) of the gem5 website.


# Ignored file types
 * log file : ``*.log``
* object files : ``*.o``
* compiled binary : ``*.bin`` ,``*.elf``, ``*.a``, ``.pyc`` , ``common/system/arm/binaries``
* m5out
* disk image : ``*.img``


