
# Attack on OPTEE secure sign

This script automatically compile a linux program and it's trusted application using everything inside the ``src`` folder, then it launched it automatically on aarch64-linux using gem5.
It uses the provided ``optee_main.py`` (and its sub-part in ``config/``) as a configuration.

# Dependencies

This example uses ``aarch64-none-linux-gnu-gcc`` for compiling the target binary.

This example also uses ``mke2fs`` to build image 

This example also use the OP-TEE trusted firmware that can be built using the lib ``optee_tf-a``:
you can build it by using :
    cd ../../lib/optee_tf-a/
    make
# Building 

You can use the default make commands to build this example:
    make
# Makefile : 

There are 4 make files:

- ``Makefile`` : it's the main makefile that handle gem5 configuration and main configuration of the project
- ``host.mk`` : It's the makefile for building the host (victim) running on linux
- ``attack.mk`` : it's the makefile for building the attack running on linux
- ``ta_mk/sub.mk`` and ``ta_mk/Makefile``are both used to build the TA and are mostly configured through the main ``Makefile`` for the project.

# Folders:

The example is composed of the following folders:

- ``config``: contains the gem5 configuration files that are split in different parts
- ``res`` : this is where results are stored (this folder is ignored by git)
- ``obj`` : contains object files for building binaries
- ``obj`` : contains library files for building binaries
- ``bin`` : contains the target binaries
- ``system`` : this is the system folder need by gem5 (it contains the ``semihosting`` folder used by u-boot)
- ``ta_mk`` : makefile dir for the Trusted Application (contains specific sources for making the TA)
- ``mnt`` : folder that will become the root of the secondary disk (which is mounted on ``/mnt`` in the simulation)
- ``scripts`` : contains python scripts that interact with the simulation or process its results.

# Sources

Sources are located in ``src/`` or ``include/`` :

- ``src/host `` : Source for building Host on Linux
- ``src/attack `` : Source for building the Attack
- ``src/ta `` : Source for building the Trusted application
- ``include/`` : Common include files (included in the 3 targets)
- ``include/attack`` : Include files for the attack.
- ``include/host`` : Include files for the host/victim

# Cleanup
To clean the repository you can use :

    make clean

# Launching the example

You can automatically launch the example using :

    make gem5_q
On next call boot will be skipped using a checkpoint.

You can automatically launch from the start (though the full boot):

    make gem5_qr
You can automatically start from roi using :

    make gem5_roi

This will automatically try to take a checkpoint after linux booting to launch the built binary from this point onward.
This process can take time for the first boot.

If you change the architecture and or you face problem with the checkpoint. You should delete the m5out directory:

    make clean_m5out

# Debugging 
You can also debug everything that is not dynamically loaded: Trusted firmware, OP-TEE, U-boot and Linux
    make tee_gdb

# Trusted application
Most of the configuration has to be done in ``Makefile`` they are however other file that can't prevent a built TA from working :
- ``ta_mk/user_ta_header_defines.h`` contains information that are stored inside the application header and describe how the TA is loaded.
- The ``TA_BINARY`` From the ``Makefile`` have to agree with the ``TA_UUID`` define from ``ta_mk/user_ta_header_defines.h`` 
# Attacking
I use these line to dissassemble the victim and search for good victim lines:

    aarch64-none-elf-objdump -S ../../lib/optee_tf-a//optee_os/out/arm/core/tee.elf --disassemble=mbedtls_mpi_exp_mod
    aarch64-none-elf-objdump -S ../../lib/optee_tf-a//optee_os/out/arm/core/tee.elf --disassemble=mbedtls_mpi_montmul

Current victim candidate :
* 0x6062780 (0x6062740)
* 0x6063180
* 0x6063080
## foreign line

    0x8eb6e2740:2
    >>> addr_list[-1]
    0x802f3180:24486
    >>> addr_list[-2]
    0x6092740:2908
    >>> addr_list[-3]
    0x6093080:1555
    >>> addr_list[-4]
    0x80643080:1100
    >>> addr_list[-4]
    KeyboardInterrupt
    >>> addr_list[-5]
    0x802e2740:948
    >>> addr_list[-6]
    0x802a3180:769
    >>> addr_list[-7]
    0x6093180:680
    >>> addr_list[-8]
    0x8f9cf2740:610
    >>> addr_list[-9]
    0x803e3080:504
    >>> 

## Idée de script :

ne pas lancer l'attaque: Utiliser le cache flush depuis gdb pour faire une pseudo attack qui scan les ligne de cache à chaque event pour trouver de bone victimes :

* Elle sont absente au event autres
* Elle sont dans les bonnes espaces (0x600000)

prospect


# Contact
> Quentin Forcioli : <quentin.forcioli@telecom-paris.fr>