ENTRY(_Reset)
OUTPUT_ARCH (aarch64)

BOOT_ADDRESS = 0x00000000  ;/*gem5*/
GEM5_BADDR = 0x80000000 ; /*gem5*/
/*RASPI_BADDR = 0x00080000 ; /*raspi pi*/
RASPI_BADDR = 0x00000000 ; /*raspi pi*/

/*BASE_ADDRESS = 0x80000000  ;/*gem5*/



/*MEMORY 
{
	bootmem (rx) : ORIGIN = 0x00000000, LENGTH = 128M
	kernelmem (rx) : ORIGIN = 0x80000000, LENGTH = 128M
	mem (rx) : ORIGIN = BASE_ADDRESS, LENGTH = 128M
}*/


//#define EL2_BOOT

SECTIONS
{
	#ifdef GEM5_BOOT
		. = BASE_ADDRESS;
	
		.boot ALIGN(4K) : {
			_sro_sections = .;
			_bootmem_start = .;
			_sboot = .;
			obj/boot.o(.text)
			obj/boot.o(.stack)
			_eboot = .;
		}
	
		.sec_cpu_start BASE_ADDRESS + 0x0000fff8 :  { 
			*(.sec_cpu_start)
		}
		.boot_kernel BASE_ADDRESS + 0x00080000: {  
			_sboot = .;
			obj/boot.o(.kernel_start)
			_eboot = .;
		}
	#else 
		#ifdef BOOTMEM
		. = BASE_ADDRESS;
		.boot0 : {
			obj/boot.o(.text.boot0*)
		}
		#else
			. = BASE_ADDRESS + 0x00080000 ;
		#endif
		.boot : {
			_sro_sections = .;
			_bootmem_start = .;
			_sboot = .;
			obj/boot.o(.text)
			obj/boot.o(.text.*)
			obj/boot.o(.stack)
			_eboot = .;
		} =0x0
		.boot_kernel ADDR(.boot) + SIZEOF(.boot): {  
			obj/boot.o(.kernel_start)
		}
	#endif
	
	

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
    .user_ro ALIGN(4K) :  { 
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
		/*libaarch64_basic_kernel.a(*)*/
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
	
	_bootmem_end  = .;
	_end = .;
	#ifdef INCLUDE_DBG
		.debug_info :  {  *(.debug_info)  }
	#else
		/DISCARD/ : {  *(.sec_cpu_start*) *(.comment) *(.debug_*)}
	#endif
}