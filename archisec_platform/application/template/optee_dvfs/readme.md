# Linux on aarch64 with optee
This script automatically compile a linux program and it's trusted application using everything inside the ``src`` folder, then it launched it automatically on aarch64-linux using gem5.
It uses a provided ``optee_bm.py`` as configuration.
# Dependencies
This example uses ``aarch64-none-linux-gnu-gcc`` for compiling the target binary.

This example also uses ``mke2fs`` to build image 

This example also use the OP-TEE trusted firmware that can be built using the lib ``optee_tf-a``:
you can build it by using :
    
    cd ../../lib/optee_tf-a/
    make
# Building 
You can use the default make commands to build this example :
    
    make
# Makefile : 
There are 4 make file:
- ``Makefile`` : it's the main makefile that handle gem5 configuration and main configuration of the project
- ``h_make`` : It's the makefile for building the host (victim) running on linux
- ``a_make`` : it's the makefile for building the attack running on linux
- ``ta_mk/sub.mk`` and ``ta_mk/Makefile`` which are both used to build the TA and are mostly configured through the main ``Makefile`` for the project.


# Sources
Source are located in ``src/`` :
- ``src/host `` : Source for building Host on linux
- ``src/attack `` : Source for building the Attack
- ``src/ta ``: Source for building the Trusted application
# Cleanup
To clean the repository you can use :

    make clean

# Launching the example
You can automatically launch the example using :

    make gem5_q
On next call boot will be skipped using checkpoint.

You can automatically launch from the start (though the full boot):

    make gem5_qr
You can automatically start from roi using :

    make gem5_roi

This will automatically try to take a checkpoint after linux booting to launch the built binary from this point onward.
This process can take time for the first boot.

If you change the architecture and or you face problem with the checkpoint. You should delete the m5out directory:

    make clean_m5out

# Debugging 
You can also debug everything that is not dynamically loaded : Trusted firmware, OP-TEE, U-boot and Linux :
    make tee_gdb

# Trusted application
Most of the configuration has to be done in ``Makefile`` they are however other file that can't prevent a built TA from working :
- ``ta_mk/user_ta_header_defines.h`` contains information that are stored inside the application header and describe how the TA is loaded.
- The ``TA_BINARY`` From the ``Makefile`` have to agree with the ``TA_UUID`` define from ``ta_mk/user_ta_header_defines.h`` 
# Attacking
    0x6062478 => 0x478 => 0x440 => [(0x440+i)//64 for i in range(0,0xf000,0x1000)]

# Contact
> Quentin Forciol : <quentin.forcioli@telecom-paris.fr>