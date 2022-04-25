# OP-TEE and arm Trusted firmware A
This is a makefile with some configuration file that will automatically download optee-3.12 and build it with buildroot, trusted-firmware and linux.

# Output
The ``makefile`` script produce different output that are located in :
* ``binaries`` for all binaries and bootrom.
* ``disks`` for all disk images
* ``semihosting`` for Linux and other things that use u-boot semihosting implementation to be dynamically updated.
# Dependencies
This script uses ``aarch64-linux-gnu-gcc`` and ``arm-linux-gnueabihf-gcc`` to build op-tee, linux and tfa.
It probably require also  ``python-crypto`` and ``python3-crypto``.
It also require being able to build ``gem5``.

# Building 
You can use the default make commands to build this example :
    
    make all
# Cleanup
To clean the repository you can use  (it won't clean the sources):

    make clean

To clean the sources and the build run :

     make clean_all

# Configuration
The library come with configuration file, to be able to launch the firmware on gem5

## U-boot
    u-boot.config

    u-boot_config

## Buildroot
    out-br.config


    make buildroot_config

out_br:
    make buildroot_out-br_config

## Linux
    linux.config


    make linux-config


# Contact
> Quentin Forciol : <quentin.forcioli@telecom-paris.fr>