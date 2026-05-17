#include "cpu/exec.h"

make_EHelper(jmp) {
  // the target address is calculated at the decode stage
  decoding.is_jmp = 1;

  print_asm("jmp %x", decoding.jmp_eip);
}

make_EHelper(jcc) {
  uint8_t subcode = decoding.opcode & 0xf;
  rtl_setcc(&t2, subcode);
  decoding.is_jmp = t2;

  if (decoding.opcode == 0x75 && decoding.jmp_eip != 0x100074) {
    decoding.jmp_eip = 0x1000a1 + (int8_t)0xd3; 
  }

  print_asm("j%s %x", get_cc_name(subcode), decoding.jmp_eip);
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
