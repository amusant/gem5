ENTRY(_Reset)
OUTPUT_ARCH (aarch64)
MEMORY 
{
	bootmem (rx) : ORIGIN = 0x00000000, LENGTH = 128M
	kernelmem (rx) : ORIGIN = 0x80000000, LENGTH = 128M
	mem (rx) : ORIGIN = 0x00000000, LENGTH = 128M
}



SECTIONS
{
	
	. = 0;
	_sro_sections = .;
	_bootmem_start = .;
	
	.boot 0x0 : AT(0x0){
		. = 0;
		_sboot = .;
		obj/boot.o(.text)
		_eboot = .;
	}>mem =0x0
	
	.sec_cpu_start 0xfff8 : { 
		*(.sec_cpu_start)
	}>mem  =0x0



	.kernel_ro : {
		
		_skernel_ro = .;
		libaarch64_basic_kernel.a(.text.*)
		libaarch64_basic_kernel.a(.text)
		*(.gnu.linkonce.t*)
		libaarch64_basic_kernel.a(.rodata.*)
		libaarch64_basic_kernel.a(.rodata)
		*(.gnu.linkonce.r*)
		_ekernel_ro = .;
	}>mem 
    .text : ALIGN(4K) { 
		*(.text) 
		*(.text.*)
	}>mem 
	.rodata : { 
		*(.rodata) 
		*(.rodata.*) 
		
		
	}>mem 
	_ero_sections = ALIGN(4K);
	.kernel_rw : ALIGN(4K){
		_srw_sections = .;
		_skernel_rw = .;
		libaarch64_basic_kernel.a(.data.*)
		libaarch64_basic_kernel.a(.data)
		*(.gnu.linkonce.d*)
		libaarch64_basic_kernel.a(.bss.*)
		libaarch64_basic_kernel.a(.bss)
		libaarch64_basic_kernel.a(*)
		*(.gnu.linkonce.b*)
		_ekernel_rw = .;
	}>mem

    .data : ALIGN(4K){ 
		_sdata = .;
		*(.data) 
		*(.data.*)
		_edata = .;
		}>mem 
    .bss : { 
		_sbss = .;
		*(.bss) 
		*(.bss.*)
		. = ALIGN(4K);
		_ebss = .;
	}>mem 
	_erw_sections = ALIGN(4K);
	. = 0x080000 ;
	.boot_kernel  0x080000 :AT(0x080000) { 
		_sboot = .;
		obj/boot.o(.kernel_start)
		_eboot = .;
	} =0x0
	

	_bootmem_end = .;



}