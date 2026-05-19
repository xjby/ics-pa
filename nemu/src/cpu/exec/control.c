#include "cpu/exec.h"
//#include "helper.h"
make_EHelper(jmp) {
  decoding.jmp_eip = decoding.seq_eip + id_dest->simm;
  decoding.is_jmp = 1;
  
  print_asm("jmp %x", decoding.jmp_eip);
}


bool check_cc(uint32_t cc) {
  cc = cc & 0xf; 
  bool invert = cc & 0x1;
  bool match = false;
  switch (cc >> 1) {
    case 0: 
      match = (cpu.eflags.OF == 1);
      break;
    case 1: 
      match = (cpu.eflags.CF == 1);
      break;
    case 2: 
      match = (cpu.eflags.ZF == 1);
      break;
    case 3: 
      match = (cpu.eflags.CF == 1 || cpu.eflags.ZF == 1);
      break;
    case 4: 
      match = (cpu.eflags.SF == 1);
      break;
    case 5: 
      match = false; 
      break;
    case 6:
      match = (cpu.eflags.SF != cpu.eflags.OF);
      break;
    case 7:
      match = (cpu.eflags.ZF == 1 || cpu.eflags.SF != cpu.eflags.OF);
      break;
  }

  return invert ? !match : match;
}
make_EHelper(jcc) {
  uint32_t cc = decoding.opcode & 0xf;
  bool b = check_cc(cc);
  
  if (b) {
    decoding.is_jmp = 1;
    decoding.jmp_eip = decoding.seq_eip + id_dest->simm;
    
    printf("DEBUG: jcc 条件成立，跳转目标: 0x%x\n", decoding.jmp_eip);
  } else {
    decoding.is_jmp = 0;
  }
}
make_EHelper(jmp_rm) {
  decoding.jmp_eip = id_dest->val;
  decoding.is_jmp = 1;

  print_asm("jmp *%s", id_dest->str);
}

make_EHelper(call) {
  cpu.esp -= 4;
  vaddr_write(cpu.esp, 4, decoding.seq_eip);
  decoding.is_jmp = 1;
  decoding.jmp_eip = decoding.seq_eip + id_dest->simm;
  print_asm("call %x", decoding.jmp_eip);
}
make_EHelper(ret) {
    // 1. 先用 rtl_lm 读取栈顶的返回地址
    rtl_lm(&t0, &cpu.esp, 4);
    
    // --- 在这里加一行打印 ---
    printf("【调试】正在执行 RET，此时 ESP=0x%08x，即将弹出的返回地址是 0x%08x\n", cpu.esp, t0);
    // -----------------------

    rtl_addi(&cpu.esp, &cpu.esp, 4);
    decoding.jmp_eip = t0;
    decoding.is_jmp = 1;
    
    print_asm("ret");
}

make_EHelper(call_rm) {
    cpu.esp -= 4;
    vaddr_write(cpu.esp, 4, decoding.seq_eip);
    decoding.is_jmp = 1;
    decoding.jmp_eip = id_dest->val;
    print_asm("call *%s", id_dest->str);
}
