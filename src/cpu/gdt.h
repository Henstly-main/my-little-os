// gdt.h
#ifndef GDTH
#define GDTH

#define DESC_COUNT          3
#define NULL_SELECTOR           0x0
#define CODE_SELECTOR           0x08
#define DATA_SELECTOR           0x10

typedef struct {
    unsigned short limit_low;
    unsigned short base_low;
    unsigned char base_mid;
    unsigned char access_byte;
    unsigned char limit_high_flags;
    unsigned char base_high;
} __attribute__((packed)) DESCRIPTOR;

typedef struct {
    unsigned short limit;
    unsigned int base;
} __attribute__((packed)) GDTR;

DESCRIPTOR init_descriptor();

void configure_descriptor(DESCRIPTOR* descriptor, unsigned int base, unsigned int limit, unsigned char access_byte, unsigned char flags);

void configure_gdtr(GDTR* gdtr_reg);

extern DESCRIPTOR GDT[DESC_COUNT];

extern GDTR gdtr_reg;

#endif