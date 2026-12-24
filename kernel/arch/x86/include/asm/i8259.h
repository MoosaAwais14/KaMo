#ifndef _ASM_I8259_H
#define _ASM_I8259_H

#define PIC1 0x20 
#define PIC2 0xA0
#define PIC1_COMMAND PIC1
#define PIC1_DATA (PIC1 + 1)
#define PIC2_COMMAND PIC2
#define PIC2_DATA (PIC2 + 1)

#define PIC_MASTER_OFFSET 0x20
#define PIC_SLAVE_OFFSET 0x28

#define ICW1_ICW4 0x01      
#define ICW1_SINGLE 0x02    
#define ICW1_INTERVAL4 0x04 
#define ICW1_LEVEL 0x08    
#define ICW1_INIT 0x10    

#define ICW4_8086 0x01   
#define ICW4_AUTO 0x02  
#define ICW4_BUF_SLAVE 0x08 
#define ICW4_BUF_MASTER 0x0C
#define ICW4_SFNM 0x10

#define CASCADE_IRQ 2

#define PIC_EOI 0x20

#if !defined(__ASSEMBLER__) && !defined(LINKER_SCRIPT)

#include <kernel/irq.h>

extern const irq_chip_t legacy_pic;

#endif

#endif
