#include "add.h"
int global_uninit_var = 0;        // .bss
int global_init_var = 0x12345678; // .data
const int constant = 0xffffffff;  // .rodata

int main(){
  int var = 0;
  char *str = "1234abc";          // hello world -> .rodata

  static int local_uninit_static_var = 0;        // .bss
  static int local_init_static_var = 0xeeeeeeee; // .data
  var = add(1, 1);                               // 
  return 0;
}

