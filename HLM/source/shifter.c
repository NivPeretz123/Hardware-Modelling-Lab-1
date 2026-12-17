#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif

#ifndef GET_BIT
#define GET_BIT(val, n) ((((uint64_t)(val)) >> (n)) & 1U)
#endif

void shifter(
	//Input
  const TOP_TYPE_I*    	  x_i,      // x_i[n-1:0]
  const TOP_TYPE_I*    	  y_i,      // y_i[n-1:0]
  const TOP_OPC_TYPE*     opc_i,
	
	//Output
  TOP_TYPE_O*         	  res_o     // res_o[n:0], carry=res_o[n]
)
{
  /* q = Y[k-1,..,0] when k = log2(TOP_WIDTH_I) */
  uint32_t q_v = y_i->sig & SHIFT_MASK;
  /* c = hold the Carry (in SHR for example) */
  uint8_t c_v = 0;

  switch (opc_i->sig)
  {
  case SHL:
    res_o->sig = ((uint64_t)x_i->sig) << q_v;
    break;

  case SHR:
    c_v = q_v > 0 ? GET_BIT(x_i->sig, q_v - 1) : 0;
    res_o->sig = ((uint64_t)x_i->sig) >> q_v | ((uint64_t)c_v << TOP_WIDTH_I);
    break;

  case RLA:
    res_o->sig = ((uint64_t)x_i->sig) << 1;
    break;

  case RRA:
    c_v = GET_BIT(x_i->sig, 0);
    res_o->sig = ((uint64_t)x_i->sig) >> 1 | ((uint64_t)c_v << TOP_WIDTH_I);
    break;
  
  default:
    res_o->sig = 0;
    break;
  }
}
