# Baremetal example
This an example that can run on gem5 using a full system configuration while booting more quickly than linux.

# Dependencies 
This example uses the library : *basic_kernel*
Both are compiled with : **aarch64-none-elf-gcc**

# Running the example
The default makefile rule (called using ``make`` or ``make default``) compiles everything inside the ``src`` folder (and all the sub and sub-sub-folder).

The make file also provides several commands that launch the example on gem5 on the config file specified by ``$(CONFIG_FILE)`` inside the makefile: 
- ``gem5`` : run the example 
- ``gem5_q`` : run the example without any flag (QUIET)
- ``gem5_d`` : run the configuration with several debug flags
- ``gem5_i`` : run the example and switch to interactive mode at the end
- ``gem5_baremetal`` : run the example on a default gem5 config 
## Command line
### building example

    make

### launching gem5

    make gem5


## Updating the make file
You can update automatically an example that has been created with this template by calling :

    make update_makefile

This automatically update the makefile to take into account correction from original template.
(the current makefile will be renamed *Makefile.old*)

# Building an application
Every ``.c`` file inside the ``src`` folder (up until 3 sub-folders deep) will be automatically built into an executable that could be run with gem5 (its name is specified by the ``$(TARGET)`` variable inside the makefile).

The example also uses 2 files : ``boot.c`` and ``boot.ld`` from the library folder. 

# Boot arguments
The ``$(BOOTARGS)`` variable inside the makefile allow you to pass argument to the ``main(int argc, char* argv[])`` function of your example. Argument are path in the same way they would be on a UNIX system. (for the moment argument 0 is not the name of the program) <br>
## default

    BOOTARGS= -date '$(shell date)'

# Config : ARM_BM.py
This is a simple configuration that is compatible with any gem5 version (20.0 and Archisec version). This configuration has different parameters to change the number of CPU, the cache size and associativity and the boot arguments.

# Contact
> Quentin Forciol : <quentin.forcioli@telecom-paris.fr>