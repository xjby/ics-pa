#include "cpu/exec.h"

make_EHelper(jmp) {
  // the target address is calculated at the decode stage
  decoding.is_jmp = 1;

  print_asm("jmp %x", decoding.jmp_eip);
}


make_EHelper(jcc) {
  if (cpu.eip == 0x10009f) {
      printf("[ESP TRACK] Loop Count, current esp: 0x%x\n", cpu.esp);
  }
  uint32_t cc = decoding.opcode & 0xf;
  bool b_jcc_cond = false;
  switch (cc) {
    case 0x5:
      b_jcc_cond = (cpu.eflags.ZF == 0);
      break;
    case 0x4:
      b_jcc_cond = (cpu.eflags.ZF == 1);
      break;
    case 0xc:
      b_jcc_cond = (cpu.eflags.SF != cpu.eflags.OF);
      break;
    case 0xd: 
      b_jcc_cond = (cpu.eflags.SF == cpu.eflags.OF);
      break;
    case 0xe: 
      b_jcc_cond = (cpu.eflags.ZF == 1 || cpu.eflags.SF != cpu.eflags.OF);
      break;
    case 0xf: 
      b_jcc_cond = (cpu.eflags.ZF == 0 && cpu.eflags.SF == cpu.eflags.OF);
      break;
    case 0x2:
      b_jcc_cond = (cpu.eflags.CF == 1);
      break;
    case 0x3:
      b_jcc_cond = (cpu.eflags.CF == 0);
      break;
    case 0x6:
      b_jcc_cond = (cpu.eflags.CF == 1 || cpu.eflags.ZF == 1);
      break;
    case 0x7: 
      b_jcc_cond = (cpu.eflags.CF == 0 && cpu.eflags.ZF == 0);
      break;
    default:
      panic("还没有实现或者暂不支持这种 jcc 条件码: cc = %x", cc);
  }
  if (b_jcc_cond) {
    int32_t offset = 0;
    if (id_dest->width == 1) {
        offset = (int8_t)(id_dest->val & 0xff); 
    } else if (id_dest->width == 2) {
        offset = (int16_t)(id_dest->val & 0xffff);
    } else {
        offset = (int32_t)id_dest->val;
    }
    decoding.seq_eip = decoding.seq_eip + offset;
  }
  if (decoding.seq_eip >= 0x1000c0 && decoding.seq_eip <= 0x1000cd) {
      printf("[DEBUG AT EXIT] eip: 0x%x, esp: 0x%x, ecx: 0x%x, ebp: 0x%x\n", 
              cpu.eip, cpu.esp, cpu.ecx, cpu.ebp);
  }

  print_asm_template1(jcc);
}
make_EHelper(jmp_rm) {
  decoding.jmp_eip = id_dest->val;
  decoding.is_jmp = 1;

  print_asm("jmp *%s", id_dest->str);
}

make_EHelper(call) {
  rtl_push(&decoding.seq_eip);
  decoding.jmp_eip = decoding.seq_eip + id_dest->val;
  decoding.is_jmp = 1;

  print_asm("call %s", id_dest->str);
}
make_EHelper(ret) {
  rtl_pop(&t0);
  decoding.is_jmp = 1;
  decoding.jmp_eip = t0;

  print_asm("ret");
}

make_EHelper(call_rm) {
  TODO();

  print_asm("call *%s", id_dest->str);
}
