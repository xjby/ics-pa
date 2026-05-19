#include "cpu/exec.h"

make_EHelper(jmp) {
  // the target address is calculated at the decode stage
  decoding.is_jmp = 1;

  print_asm("jmp %x", decoding.jmp_eip);
}

make_EHelper(jcc) {
  uint8_t subcode = decoding.opcode & 0xf;
  rtl_setcc(&t2, subcode);
  
  if (t2) {
    decoding.is_jmp = 1;
    int32_t base_eip = (int32_t)(*eip); 
    
    if (decoding.opcode >= 0x70 && decoding.opcode <= 0x7f) {
      int32_t offset = (int32_t)((int8_t)(id_dest->imm & 0xff));
      decoding.jmp_eip = (uint32_t)(base_eip + offset);
    } else {
      decoding.jmp_eip = (uint32_t)(base_eip + (int32_t)id_dest->simm);
    }
  } else {
    decoding.is_jmp = 0;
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
