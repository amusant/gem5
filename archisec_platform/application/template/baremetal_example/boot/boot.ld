ENTRY(_Reset)
MEMORY 
{
	bootmem (rx) : ORIGIN = 0, LENGTH = 2M
	ramcopy (!I) : ORIGIN = 0xffff000008039000, LENGTH = 2M
}

SECTIONS
{
	_bootmem_start = .;
	.boot . :ALIGN(4K) { 
		_sro_sections = .;
		_sboot = .;
		obj/boot.o(.text) 
		_eboot = .;
	}>bootmem 
	.kernel_ro : {
		
		_skernel_ro = .;
		libaarch64_basic_kernel.a(.text.*)
		libaarch64_basic_kernel.a(.text)
		libaarch64_basic_kernel.a(.rodata.*)
		libaarch64_basic_kernel.a(.rodata)
		_ekernel_ro = .;
	}>bootmem 
    .text : ALIGN(4K) { 
		_stext = .;
		*(.text) 
		*(.text.*)
		_etext = .;
	}>bootmem 
	.rodata : { 
		_srodata = .;
		*(.rodata) 
		*(.rodata.*) 
		_erodata = .;
		
	}>bootmem 
	_ero_sections = ALIGN(4K);
	.kernel_rw : ALIGN(4K){
		_srw_sections = .;
		_skernel_rw = .;
		libaarch64_basic_kernel.a(.data.*)
		libaarch64_basic_kernel.a(.data)
		libaarch64_basic_kernel.a(.bss.*)
		libaarch64_basic_kernel.a(.bss)
		_ekernel_rw = .;
	}>bootmem 
	
    .data : ALIGN(4K){ 
		_sdata = .;
		*(.data) 
		*(.data.*)
		_edata = .;
		}>bootmem 
    .bss : { 
		_sbss = .;
		*(.bss) 
		*(.bss.*)
		*(COMMON)
		. = ALIGN(4K);
		_ebss = .;
	}>bootmem  
	_erw_sections = ALIGN(4K);
	_bootmem_end = .;
}