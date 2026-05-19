#include "cpu/exec.h"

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
    printf("DEBUG: jcc 条件成立，eip=0x%x, offset=0x%x, target=0x%x\n", 
            cpu.eip, id_dest->simm, decoding.jmp_eip);
  } else {
    decoding.is_jmp = 0;
  }
if (cpu.eip == 0x100074 || decoding.jmp_eip == 0x100074) {
    printf("DEBUG: 捕获到跳转目标 0x100074，当前指令 EIP=0x%x\n", cpu.eip);
}
}
make_EHelper(jmp_rm) {
  decoding.jmp_eip = id_dest->val;
  decoding.is_jmp = 1;

  print_asm("jmp *%s", id_dest->str);
}

make_EHelper(call) {
  rtl_push(&decoding.seq_eip);
  int32_t offset = (int32_t)id_dest->val;
  decoding.jmp_eip = decoding.seq_eip + offset;
  decoding.is_jmp = 1;

  print_asm("call %s", id_dest->str);
}
make_EHelper(ret) {
  rtl_lm(&t0, &cpu.esp, 4);
  printf("DEBUG: RET 弹出地址=0x%x, 目标EIP=0x%x\n", cpu.esp, t0);
  rtl_addi(&cpu.esp, &cpu.esp, 4);
  decoding.jmp_eip = t0;
  decoding.is_jmp = 1;
}

make_EHelper(call_rm) {
  TODO();

  print_asm("call *%s", id_dest->str);
}
