#include "nemu.h"

/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */
#include <sys/types.h>
#include <regex.h>
#include <stdlib.h>
#include <string.h>
enum {
  TK_NOTYPE = 256, TK_EQ,//==
TK_NE,// !=
TK_AND,// &&
TK_OR,// ||
TK_LT,// <
TK_GT,// >
TK_LE,// <=
TK_GE,// >=
TK_NUM//num
  /* TODO: Add more token types */

};

static struct rule {
  char *regex;
  int token_type;
} rules[] = {

  /* TODO: Add more rules.
   * Pay attention to the precedence level of different rules.
   */

  {" +", TK_NOTYPE},    // spaces
  {"\\+", '+'},         // plus
  {"==", TK_EQ},         // equal
 {" +", TK_NOTYPE},  // kong
  {"0x[0-9a-fA-F]+", TK_NUM}, // 16
  {"[0-9]+", TK_NUM},    // 10
  {"\\+", '+'},     // +
  {"-", '-'},      // -
  {"\\*", '*'},      // *
  {"/", '/'},     // /
  {"\\(", '('},      // (
  {"\\)", ')'},   // )
  {"==", TK_EQ},    // ==
  {"!=", TK_NE},   // !=
  {"&&", TK_AND},   // &&
  {"\\|\\|", TK_OR},    // ||
  {"<=", TK_LE},  // <=
  {">=", TK_GE},  // >=
  {"<", TK_LT}, // <
  {">", TK_GT},  // >

};

#define NR_REGEX (sizeof(rules) / sizeof(rules[0]) )

static regex_t re[NR_REGEX];

/* Rules are used for many times.
 * Therefore we compile them only once before any usage.
 */

void init_regex() {
  int i;
  char error_msg[128];
  int ret;

  for (i = 0; i < NR_REGEX; i ++) {
    ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
    if (ret != 0) {
      regerror(ret, &re[i], error_msg, 128);
      panic("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    }
  }
}

typedef struct token {
  int type;
  char str[32];
} Token;

Token tokens[32];
int nr_token;
bool check(int p,int q)
{
if(tokens[p].type!='('||tokens[q].type!=')')
return false;
int cnt=0;
for(int i=p;i<=q;i++)
{
if(tokens[i].type=='(')cnt++;
if(tokens[i].type==')')cnt--;
if(cnt==0&&i<q)return false;
}
return cnt==0;
}
int find(int p,int q)
{
int pos=-1,minpri=100,cnt=0;
for(int i=p;i<=q;i++)
{
int t=tokens[i].type;
if(t=='(')cnt++;
if(t==')')cnt--;
if(cnt!=0)continue;
int pri;
switch(t)
{
case TK_OR: pri=1; break;
case TK_AND: pri=2; break;
case TK_EQ: case TK_NE: pri=3; break;
case TK_LT:case TK_GT:case TK_LE:case TK_GE: pri=4; break;
case '+':case '-': pri=5; break;
case '*':case '/': pri=6; break;
default: continue;
}
if(pri<=minpri)
{
minpri=pri;
pos=i;
}
}
return pos;
}

static uint32_t eval(int p, int q, bool *success) {

if (p > q) {
*success = false;
    return 0;
  }
  if (p == q) {
    if (tokens[p].type != TK_NUM) {
*success = false;
return 0;
    }

    if (strstr(tokens[p].str, "0x") == tokens[p].str) {
return strtoul(tokens[p].str, NULL, 16);
    } else {
return atoi(tokens[p].str);
    }
  }
  if (check(p, q)) {
return eval(p + 1, q - 1, success);
  }
  int op = find(p, q);
  if (op == -1) {
*success = false;
return 0;
  }
uint32_t val1 = eval(p, op - 1, success);
 uint32_t val2 = eval(op + 1, q, success);

  switch (tokens[op].type) {
    case '+': return val1 + val2;
    case '-': return val1 - val2;
    case '*': return val1 * val2;
    case '/': return val1 / val2;
    case TK_EQ: return val1 == val2;
    case TK_NE: return val1 != val2;
    case TK_AND: return val1 && val2;
    case TK_OR:  return val1 || val2;
    case TK_LT: return val1 < val2;
    case TK_GT: return val1 > val2;
    case TK_LE: return val1 <= val2;
    case TK_GE: return val1 >= val2;
    default:
      *success = false;
      return 0;
  }
}

static bool make_token(char *e) {
  int position = 0;
  int i;
  regmatch_t pmatch;

  nr_token = 0;

  while (e[position] != '\0') {
    /* Try all rules one by one. */
    for (i = 0; i < NR_REGEX; i ++) {
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
        char *substr_start = e + position;
        int substr_len = pmatch.rm_eo;

        Log("match rules[%d] = \"%s\" at position %d with len %d: %.*s",
            i, rules[i].regex, position, substr_len, substr_len, substr_start);
        position += substr_len;

        /* TODO: Now a new token is recognized with rules[i]. Add codes
         * to record the token in the array `tokens'. For certain types
         * of tokens, some extra actions should be performed.
         */

        switch (rules[i].token_type) {
case TK_NOTYPE:
break;
default:
tokens[nr_token].type=rules[i].token_type;
strncpy(tokens[nr_token].str,substr_start,substr_len);
tokens[nr_token].str[substr_len]='\0';
nr_token++;
break;
        }

        break;
      }
    }

    if (i == NR_REGEX) {
      printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
      return false;
    }
  }

  return true;
}

uint32_t expr(char *e, bool *success) {
  if (!make_token(e)) {
    *success = false;
    return 0;
  }

  *success = true;
  uint32_t result = eval(0, nr_token - 1, success);
  return result;

  return 0;
}
