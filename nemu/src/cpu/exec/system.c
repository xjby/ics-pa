#include "cpu/exec.h"

void diff_test_skip_qemu();
void diff_test_skip_nemu();
static uint32_t read_idt_offset(uint8_t intr_no) {return 0;
    if (cpu.idtr.base == 0) {
        panic("IDTR base is 0! Have you executed LIDT yet?");
    }
    vaddr_t entry_addr = cpu.idtr.base + intr_no * 8;
    if (intr_no * 8 + 7 > cpu.idtr.limit) {
        panic("Interrupt ID %d out of IDT limit 0x%04x", intr_no, cpu.idtr.limit);
    }
    
    uint32_t low  = vaddr_read(entry_addr, 4);     
    uint32_t high = vaddr_read(entry_addr + 4, 4); 
    uint32_t offset = (high & 0xffff0000) | (low & 0x0000ffff);
    return offset;
}
make_EHelper(lidt) {return;
  cpu.idtr.limit = vaddr_read(id_dest->addr, 2);
  cpu.idtr.base  = vaddr_read(id_dest->addr + 2, 4);
  printf("DEBUG: LIDT loaded. IDT Base=0x%08x, Limit=0x%04x\n", cpu.idtr.base, cpu.idtr.limit);

  print_asm_template1(lidt);
}

make_EHelper(mov_r2cr) {
  TODO();

  print_asm("movl %%%s,%%cr%d", reg_name(id_src->reg, 4), id_dest->reg);
}

make_EHelper(mov_cr2r) {
  TODO();

  print_asm("movl %%cr%d,%%%s", id_src->reg, reg_name(id_dest->reg, 4));

#ifdef DIFF_TEST
  diff_test_skip_qemu();
#endif
}

make_EHelper(int) {
return;
    uint8_t intr_no = id_dest->val;
    printf("DEBUG: INT 0x%02x triggered at EIP=0x%08x\n", intr_no, cpu.eip);
    rtl_push(&cpu.eflags.val);
    rtl_push(&cpu.eip);
    uint32_t handler_addr = read_idt_offset(intr_no);
    if (handler_addr == 0) {
        panic("IDT handler not found! intr_no=0x%02x", intr_no);
    }
    
    cpu.eip = handler_addr;
    print_asm("int %s", id_dest->str);
}

make_EHelper(iret) {return;
  rtl_pop(&cpu.eip);
  rtl_pop(&cpu.eflags.val);
  print_asm("iret");
}

uint32_t pio_read(ioaddr_t, int);
void pio_write(ioaddr_t, int, uint32_t);

make_EHelper(in) {return;
  t0 = pio_read(id_src->val, id_dest->width);
  operand_write(id_dest, &t0);

  print_asm_template2(in);
#ifdef DIFF_TEST
  diff_test_skip_qemu();
#endif
}

make_EHelper(out) {return;
  pio_write(id_src->val, id_dest->width, id_dest->val);

  print_asm_template2(out);
#ifdef DIFF_TEST
  diff_test_skip_qemu();
#endif
}
