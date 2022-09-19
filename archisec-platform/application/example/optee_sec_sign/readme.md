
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
## victim-scan
thread : 4
    score : (12, 0, 7, 2062.5092013515155)
    mont_mul: 0x1b7 [0x6066dc0:1210, 0x802b6dc0:412, 0x802a6dc0:168, 0x80676dc0:168]
    wnd_exit: 0xc6 [0x6063180:293, 0x802f3180:147, 0x8ff793180:18, 0x80643180:1]
    wnd_start: 0xc2 [0x6063080:883, 0x8ff793080:38, 0x80643080:18, 0x6093080:4]
thread : 3
    score : (9, 0, 7, 2050.6818219256293)
    mont_mul: 0x9c [0x6062700:1210, 0x802e2700:180, 0x6092700:6]
    wnd_exit: 0xc6 [0x6063180:294, 0x802f3180:147]
    wnd_start: 0xc1 [0x6063040:883, 0x8ff793040:21, 0x6093040:4]
thread : 2
    score : (9, 0, 7, 2044.5250769821141)
    mont_mul: 0x9c [0x6062700:1210, 0x802e2700:182, 0x6092700:6, 0x81f12700:1, 0x80292700:1]
    wnd_exit: 0xc6 [0x6063180:294, 0x802f3180:147, 0x8ff793180:14]
    wnd_start: 0xc2 [0x6063080:883, 0x8ff793080:28, 0x80643080:15, 0x6093080:4]
thread : 1
    score : (8, 0, 0, 1851.7735537190083)
    mont_mul: 0x9d [0x6062740:1210, 0x802e2740:182, 0x6092740:6, 0x8f99e2740:2]
    wnd_exit: 0xc6 [0x6063180:294, 0x802f3180:147]
    wnd_start: 0xc3 [0x60630c0:965, 0x806430c0:16, 0x60930c0:4]
### avec None
thread 2:
score : (10, 1, 7, 2716.4760835993)
mont_mul: 0xf2 [0x60c3c80:1210, 0x8ff803c80:815, 0x8fac23c80:42, 0x8ff7b3c80:1, 0x8fafa3c80:1]
wnd_exit: 0xf4 [0x60c3d00:294, 0x8ff803d00:20, 0x8fac23d00:7]
wnd_start: 0xc2 [0x6063080:883, 0x8ff793080:13, 0x6093080:4, 0x80643080:4]
thread 3:
mont_mul: 0xf3 [0x60c3cc0:1209, 0x8ff803cc0:825]
wnd_exit: 0xf4 [0x60c3d00:294, 0x8ff803d00:18]
wnd_start: 0xc2 [0x6063080:883, 0x8ff793080:18, 0x6093080:4]
thread 4:
score : (18, 1, 7, 2719.496652097002)           
Top address: 0x60c3bc0:1211 0x6063180:294 0x60630c0:973
Top set: 0xef:1211 0xc6:294 0xc3:973
best_choices:
mont_mul: 0x1bd:1210 [0x6066f40:1210, 0x802b6f40:93, 0x80676f40:27, 0x8fa2b6f40:5]
wnd_exit: 0xf4:294 [0x60c3d00:294, 0x8ff803d00:14]
wnd_start: 0xc2:883 [0x6063080:883, 0x8ff793080:8, 0x80643080:7, 0x6093080:4]
false positives:
mont_mul: 0x1bd:128 [0x802b6f40:127, 0x80676f40:42, 0x8fa2b6f40:9, 0x6066f40:1]
wnd_exit: 0xf4:126 [0x8ff803d00:125, 0x60c3d00:1, 0x81cb3d00:1, 0x8fac23d00:1]
wnd_start: 0xc2:146 [0x8ff793080:127, 0x80643080:74, 0x6093080:13]
## Idée de script :

ne pas lancer l'attaque: Utiliser le cache flush depuis gdb pour faire une pseudo attack qui scan les ligne de cache à chaque event pour trouver de bone victimes :

* Elle sont absente au event autres
* Elle sont dans les bonnes espaces (0x600000)

prospect


# Contact
> Quentin Forcioli : <quentin.forcioli@telecom-paris.fr>