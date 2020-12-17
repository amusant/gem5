# Baremetal Cache attacks
This example demonstrates some possible cache attacks from a CPU to another. It is a start to build representative more advance example that extract secret while having execution privilege.

# Dependencies 
This example uses the library : *basic_kernel*
Both are compiled with : **aarch64-none-elf-gcc**

The python extraction code use *python3*, *numpy*, *re*,*threading*,*subprocess*,*matplotlib* and *pytorch*. All can be installed using pip3.


# Building 
You can use the default make commands to build this example :
    
    make

# Launching the example
You can automatically launch the example using :

    make gem5

# Demonstrating cache extraction
You can automatically launch the example using :

    make cache_attacks

you can also directly launch the python script using :

    python3 scripts/cache_timing/main.py 

There are several parameters, you can change to demonstrate different configuration of CPUs/caches and the use of different extraction method.

# Cleanup

# Config : ARM_BM.py
This is a simple configuration that is compatible with any gem5 version (20.0 and Archisec version). This configuration has different parameters to change the number of CPU, the cache size and associativity and the boot arguments.