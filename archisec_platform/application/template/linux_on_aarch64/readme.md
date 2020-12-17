# Linux on aarch64
This script automatically compile a program that works on linux using everything inside the ``src`` folder, then it launched it automatically on aarch64-linux using gem5.
It uses the classical ``example/fs.py`` that you can find inside the gem5 config directory.



# Dependencies
This example uses aarch64-none-linux-gnu-gcc for compiling the target binary.

This example also uses ``guestmount`` and ``guestfish`` to build image and mounted them without requiring root privileges. 

Finally, This example uses headless-trusty-ubuntu image that you can find on the gem5 website. This image can be downloaded [here](https://www.gem5.org/documentation/general_docs/fullsystem/guest_binaries) and then decompressed inside the ``common/system/arm/disks`` folder.

# Building 
You can use the default make commands to build this example :
    
    make

# Launching the example
You can automatically launch the example using :

    make gem5
This will automatically try to take a checkpoint after linux booting to launch the built binary from this point onward.
