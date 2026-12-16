#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif


void logic(
	//Input
  const TOP_TYPE_I*    	  x_i,    // x_i[n-1:0]
  const TOP_TYPE_I*    	  y_i,    // y_i[n-1:0]
  const TOP_OPC_TYPE*     opc_i,
	
	//Output
  TOP_TYPE_O*         	  res_o   // res_o[n:0], carry=res_o[n]=0
)
{
  TOP_TYPE_O res_w;

  switch (opc_i->sig)
  {
  case  NOTX:
    res_w.sig = ~x_i->sig;
    break;
  case  NOTY:
    res_w.sig = ~y_i->sig;
    break;
  case  OR:
    res_w.sig = x_i->sig | y_i->sig;
    break;
  case  AND:
    res_w.sig = x_i->sig & y_i->sig;
    break;
  case  XOR:
    res_w.sig = x_i->sig ^ y_i->sig;
    break;
  case  NOR:
    res_w.sig = ~(x_i->sig | y_i->sig);
    break;
  case  NAND:
    res_w.sig = ~(x_i->sig & y_i->sig);
    break;
  case  XNOR:
    res_w.sig = ~(x_i->sig ^ y_i->sig);
    break;
  default:
    res_w.sig = 0;
    break;
  }

  res_o->sig = res_w.sig & TOP_MASK_I;
}

