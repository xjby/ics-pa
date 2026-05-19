#include "cpu/exec.h"

make_EHelper(mov) {
  operand_write(id_dest, &id_src->val);
  print_asm_template2(mov);
}
make_EHelper(push) {
    rtl_subi(&cpu.esp, &cpu.esp, 4);
    rtl_sm(&cpu.esp, 4, &id_dest->val); // 将操作数写入栈内存
    
    // --- 加上这行调试 ---
    printf("DEBUG: PUSH operation, pushing 0x%08x to address 0x%08x\n", 
            id_dest->val, cpu.esp);
    // -------------------
    
    print_asm_template1(push);
}
make_EHelper(pop) {
    rtl_pop(&t0);
    operand_write(id_dest, &t0);
    printf("DEBUG: POP operation, writing 0x%08x to register %d, new ESP=0x%08x\n", 
            t0, id_dest->reg, cpu.esp);
    print_asm_template1(pop);
}

make_EHelper(pusha) {
  TODO();

  print_asm("pusha");
}

make_EHelper(popa) {
  TODO();

  print_asm("popa");
}

make_EHelper(leave) {
    cpu.esp = cpu.ebp;
    cpu.ebp = vaddr_read(cpu.esp, 4);
    cpu.esp += 4;
    print_asm("leave");
}
make_EHelper(cltd) {
  if (decoding.is_operand_size_16) {
    TODO();
  }
  else {
    TODO();
  }

  print_asm(decoding.is_operand_size_16 ? "cwtl" : "cltd");
}

make_EHelper(cwtl) {
  if (decoding.is_operand_size_16) {
    TODO();
  }
  else {
    TODO();
  }

  print_asm(decoding.is_operand_size_16 ? "cbtw" : "cwtl");
}

make_EHelper(movsx) {
  id_dest->width = decoding.is_operand_size_16 ? 2 : 4;
  rtl_sext(&t2, &id_src->val, id_src->width);
  operand_write(id_dest, &t2);
  print_asm_template2(movsx);
}

make_EHelper(movzx) {
  id_dest->width = decoding.is_operand_size_16 ? 2 : 4;
  if (id_src->width == 1) {
    t0 = id_src->val & 0xff;        
  } else if (id_src->width == 2) {
    t0 = id_src->val & 0xffff;     
  } else {
    t0 = id_src->val;
  }
  operand_write(id_dest, &t0);

  print_asm_template2(movzx);
}

make_EHelper(lea) {
  rtl_li(&t2, id_src->addr);
  operand_write(id_dest, &t2);
  print_asm_template2(lea);
}


