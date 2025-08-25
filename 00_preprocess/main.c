#ifdef MACRO_A
#include "test.h"
#else 
#include "add.h"
#endif

#define ONE (1)

// comment
int main(){
  int var = 0;
  var = add(ONE,ONE);

  return 0;
}
