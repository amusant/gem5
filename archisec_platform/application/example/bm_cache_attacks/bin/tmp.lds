ENTRY(_Reset)
OUTPUT_ARCH (aarch64)

BOOT_ADDRESS = 0x00000000 ;
GEM5_BADDR = 0x80000000 ;

RASPI_BADDR = 0x00000000 ;
SECTIONS
{

  . = GEM5_BADDR;

  .boot ALIGN(4K) : {
   _sro_sections = .;
   _bootmem_start = .;
   _sboot = .;
   obj/boot.o(.text)
   obj/boot.o(.stack)
   _eboot = .;
  }

  .sec_cpu_start GEM5_BADDR + 0x0000fff8 : {
   *(.sec_cpu_start)
  }
  .boot_kernel GEM5_BADDR + 0x00080000: {
   _sboot = .;
   obj/boot.o(.kernel_start)
   _eboot = .;
  }
 . = ADDR(.boot_kernel) + SIZEOF(.boot_kernel);

 .kernel_ro ALIGN(4K) : {
  _skernel_ro = .;
  libaarch64_basic_kernel.a(.text.*)
  libaarch64_basic_kernel.a(.text)
  *(.gnu.linkonce.t*)
  libaarch64_basic_kernel.a(.rodata.*)
  libaarch64_basic_kernel.a(.rodata)
  *(.gnu.linkonce.r*)
  _ekernel_ro = ALIGN(4K);

 }
    .user_ro ALIGN(4K) : {
  _suser_ro = .;
  *(.text)
  *(.text.*)
  *(.rodata)
  *(.rodata.*)
  _ero_sections = ALIGN(4K);
  _euser_ro = ALIGN(4K);
 }

 .kernel_rw ALIGN(4K) : {
  _srw_sections = .;
  _skernel_rw = .;
  libaarch64_basic_kernel.a(.data.*)
  libaarch64_basic_kernel.a(.data)
  *(.gnu.linkonce.d*)
  *(.gnu.linkonce.b*)

  *(.gnu.linkonce.*)
  *(.got)
  *(.got.plt)
  *(.gnu*)
  *(.note*)
  *(.eh_frame*)
  *(COMMON)
  _ekernel_rw = .;
 }

    .user_data ALIGN(4K) : {
  _suser_data = .;
  *(.data)
  *(.data.*)
  _euser_data = .;
  }
    .bss ALIGN(4K) : {
  _sbss = .;
  libaarch64_basic_kernel.a(.bss.*)
  libaarch64_basic_kernel.a(.bss)
  *(.bss)
  *(.bss.*)
  . = ALIGN(4K);
  _ebss = .;
  _erw_sections = ALIGN(4K);
 }

 _bootmem_end = .;
 _end = .;



  /DISCARD/ : { *(.sec_cpu_start*) *(.comment) *(.debug_*)}

}
