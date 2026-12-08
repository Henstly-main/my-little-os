// gdt_flush.h
#ifndef GDT_FLUSH_H
#define GDT_FLUSH_H

#include "gdt.h"
void load_gdt(GDTR* gdtr);

GDTR* v_gdt_access(GDTR* out_gdt);

#endif