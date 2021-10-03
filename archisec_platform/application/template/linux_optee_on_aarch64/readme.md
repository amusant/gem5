# Linux on aarch64 with optee
This script automatically compile a linux program and it's trusted application using everything inside the ``src`` folder, then it launched it automatically on aarch64-linux using gem5.
It uses a provided ``optee_bm.py`` as configuration.



# Dependencies
This example uses ``aarch64-none-linux-gnu-gcc`` for compiling the target binary.

This example also uses ``mkfs2`` to build image 

This example also use the OP-TEE trusted firmware ``optee_tf-a``:
you can build it by using :
    
    cd ../../lib/optee_tf-a/
    make
# Building 
You can use the default make commands to build this example :
    
    make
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

# Terminal

    make m5term
# Debugging 

    make tee_gdb

# Contact
> Quentin Forciol : <quentin.forcioli@telecom-paris.fr>