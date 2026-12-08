// kmain.c
#include "io.h"
#include "drivers/serial.h"
#include "drivers/fb_write.h"
#include "stdio.h"
#include "cpu/gdt.h"
#include "cpu/gdt_flush.h"




int kmain(){
    fb_configure_color_attribute(FB_WHITE, FB_BLACK);    
    serial_configure_com1_port(CONF_DIVISOR, CONF_8N1_LINE_PORT, CONF_FIFO_PORT, CONF_MODEM_PORT);
    
    if(serial_is_thre_fifo_empty(SERIAL_COM1_BASE) == 0x20){
        fb_print("COM1 READY!!!");
    }else{
        fb_print("COM1 NOT READY!!!\n");
    }
    
    serial_data_port_pushl("Hello from kernel!\n");

    _Static_assert(sizeof(DESCRIPTOR)==8,"Invalid size of  descriptor");
    _Static_assert(sizeof(GDTR)==6, "Invalid size of GDTR register");


    GDT[0] = init_descriptor();
    GDT[1] = init_descriptor();
    GDT[2] = init_descriptor();
    
    configure_descriptor(GDT+1,0x00000000, 0xFFFFF, 0x9A, 0xC); // code descriptor
    
    configure_descriptor(GDT+2, 0x00000000, 0xFFFFF, 0x92, 0xC); // data descriptor
    
    configure_gdtr(&gdtr_reg);
    load_gdt(&gdtr_reg);

    GDTR access_gdt = {.base=0, .limit=0};
    if(v_gdt_access(&access_gdt)!=0 && (access_gdt.base==gdtr_reg.base && access_gdt.limit==gdtr_reg.limit)){
        serial_data_port_pushl("GDT LOADED!!!");
        fb_print("GDT LOADED!!!");
    }

    return 0;
}


