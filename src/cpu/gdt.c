// gdt.c
#include "gdt.h"
#include "gdt_flush.h"

DESCRIPTOR GDT[DESC_COUNT];

GDTR gdtr_reg;

DESCRIPTOR init_descriptor(){
    DESCRIPTOR descriptor;
    descriptor.limit_low = 0x0000;
    descriptor.base_low = 0x0000;
    descriptor.base_mid = 0x0000;
    descriptor.access_byte = 0x00;
    descriptor.limit_high_flags = 0x00;
    descriptor.base_high = 0x00;

    return descriptor;
}

void configure_descriptor(DESCRIPTOR* descriptor, unsigned int base, unsigned int limit, unsigned char access_byte, unsigned char flags){
    descriptor->limit_low = limit & 0x0000FFFF;
    descriptor->base_low = base & 0x0000FFFF;
    descriptor->base_mid = (base & 0x00FF0000) >> 16;
    descriptor->access_byte = access_byte;
    descriptor->limit_high_flags = ((limit >> 16) & 0x0F) | ((flags << 4) & 0xF0);
    descriptor->base_high = (base & 0xFF000000) >> 24;
}

void configure_gdtr(GDTR* gdtr_reg){
    gdtr_reg->base = (unsigned int)GDT;
    gdtr_reg->limit = sizeof(GDT)-1;
}

