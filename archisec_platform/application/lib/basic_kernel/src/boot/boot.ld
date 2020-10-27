ENTRY(_Reset)
SECTIONS
{
	_sboot = .;
    .boot . : { obj/boot.o(.text) }
	_eboot = .;
	
    .text : { 
		_stext = .;
		*(.text) 
		*(.text.*)
		_etext = .;
	}
	
	
	.rodata : { 
		_srodata = .;
		*(.rodata) 
		*(.rodata.*) 
		_erodata = .;
	}
	
	
    .data : ALIGN(4K){ 
		_sdata = .;
		*(.data) 
		*(.data.*)
		_edata = .;
		}

    .bss : { 
		_sbss = .;
		*(.bss) 
		*(.bss.*)
		*(COMMON)
		. = ALIGN(4K);
		_ebss = .;
	}
	
	
    PROVIDE (end = .)   ;
}