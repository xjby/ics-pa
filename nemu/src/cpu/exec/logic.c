#include "cpu/exec.h"

make_EHelper(test) {
 rtl_and(&t0, &id_dest->val, &id_src->val);
  rtl_update_ZFSF(&t0, id_dest->width);
  t1 = 0;
  rtl_set_CF(&t1);
  rtl_set_OF(&t1);

  print_asm_template2(test);
}

make_EHelper(and) {
  uint32_t result = id_dest->val & id_src->val;
  operand_write(id_dest, &result);
  rtl_update_ZFSF(&result, id_dest->width);
  rtl_li(&t0, 0);
  rtl_set_CF(&t0);
  rtl_set_OF(&t0);
  print_asm_template2(and);
}

make_EHelper(xor) {
  uint32_t result = id_dest->val ^ id_src->val;
  operand_write(id_dest, &result);
  rtl_update_ZFSF(&result, id_dest->width);
  rtl_li(&t0, 0);
  rtl_set_CF(&t0);
  rtl_set_OF(&t0);
  print_asm_template2(xor);
}

make_EHelper(or) {
  uint32_t result = id_dest->val | id_src->val;
  operand_write(id_dest, &result);
  rtl_update_ZFSF(&result, id_dest->width);
  rtl_li(&t0, 0);
  rtl_set_CF(&t0);
  rtl_set_OF(&t0);
  print_asm_template2(or);
}

make_EHelper(sar) {
  int32_t val = (int32_t)id_dest->val;
  uint32_t shift = id_src->val & 0x1F;
  val = val >> shift;
  uint32_t result = (uint32_t)val;
  operand_write(id_dest, &result);
  rtl_update_ZFSF(&result, id_dest->width);

  print_asm_template2(sar);
}

make_EHelper(shl) {
  uint32_t val = id_dest->val;
  uint32_t shift = id_src->val & 0x1F;
  
  val = val << shift;
  
  operand_write(id_dest, &val);
  rtl_update_ZFSF(&val, id_dest->width);

  print_asm_template2(shl);
}

make_EHelper(shr) {
  uint32_t val = id_dest->val;
  uint32_t shift = id_src->val & 0x1F;
  
  val = val >> shift;
  
  operand_write(id_dest, &val);

  rtl_update_ZFSF(&val, id_dest->width);

  print_asm_template2(shr);
}

make_EHelper(setcc) {
  uint8_t subcode = decoding.opcode & 0xf;
  rtl_setcc(&t2, subcode);
  operand_write(id_dest, &t2);
  print_asm("set%s %s", get_cc_name(subcode), id_dest->str);
}

make_EHelper(not) {
  TODO();

  print_asm_template1(not);
}
