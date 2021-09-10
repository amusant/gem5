
# Basic kernel
This library is a set of tools that automatically configure an ARM processor to have support for :
 - MMU (needed to have the cache)
 - malloc/free/calloc (needed for printf and libc)
 - reserved space for each CPU (heap and stack)
 - Support for boot arguments (path though the DeviceTreeBlob)
 - Support for multiple UART (automatically configure using DeviceTreeBlob)
 


# Requirement
To compile this library, you need:
- that ``aarch64-none-elf-gcc`` be added to the path (or callable anywhere (the makefile also support windows``.exe``)).

When the library is compiled, a version is copied to this directory (``libaarch64_basic_kernel.a``). This is the version that will be seen by other projects that are using the library.


# Boot Process
Boot is handle mainly through the file ``src/basic_boot.c`` :
 - ``init_CPU0(void* DTB_addr,void* kernel_pos)`` : handle the first phase and is only called for CPU0 while the other wait.
 -  ``init_CPUn(void* ram_base)``: handle the first phase for all other CPU and is run by all other CPUs after init_CPU0 finished
 -  ``_start_ns()`` : is the second phase and is called by all CPUS (including CPU0) once the first phase is finished (either ``init_CPUn`` or ``init_CPU0``).
- ``call_first_function()`` is the last phase which handle calling the ``main(argc,argv)`` function


# Source structure
the source is split between two directories ``include`` and ``src``. ``src`` contains the ``.c`` files and ``include`` contains ``.h`` files. They share the same sub-folders structure.
<br>
Source sub-folders:
- ``aarch64`` these are code fragments that provide tools to develop on aarch64 (they don't need a kernel to work)
- ``tools`` this are tools to implement a kernel (they rely on ``aarch64`` source file), they couldn't be used simply on a usual linux system and require somme control.
- `` kernel`` this is the kernel implementation
- ``libfdt`` this is the libfdt source code directly imported from the linux kernel (this provide an API to explore DeviceTreeBlob)


# Contact
> Quentin Forciol : <quentin.forcioli@telecom-paris.fr>