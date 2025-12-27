global paging_load_page_directory
global paging_enable

paging_load_page_directory:
    mov eax, [esp + 4]
    mov cr3, eax
    ret

paging_enable:
    mov eax, cr0
    or eax, 0x80000000
    mov cr0, eax
    ret

