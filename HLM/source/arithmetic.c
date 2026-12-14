#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif


void arithmetic(
	//Input
  const TOP_TYPE_I*    	  x_i,    // x_i[n-1:0]
  const TOP_TYPE_I*    	  y_i,    // y_i[n-1:0]
  const TOP_OPC_TYPE*     opc_i,
	
	//Output
  TOP_TYPE_O*         	  res_o   // res_o[n:0], carry=res_o[n]
)
{
	/*
	 * Multiplying 32 bit number by 32 bit number can produce a 64 bit number,
	 * so we want to work with 64 bits, avoid losing bits in the process and saving the carry as well,
	 * and then take only the rightmost n + 1 bits
	 */
	uint64_t x_v = x_i->sig;
	uint64_t y_v = y_i->sig;
	uint64_t res_v = 0; //default

	switch (opc_i->sig)
	{
		case  ADD:
			res_v = x_v + y_v;
			break;
		case  SUB:
			res_v = x_v - y_v;
			break;
		case  MUL:
			res_v = x_v * y_v;
			break;
		case  NEG:
			res_v = 0 - x_v;
			break;

		default:
			break;
	}
	// extracting the rightmost n + 1 bits of the result
	res_o->sig = res_v & (TOP_MSBMASK_O | TOP_MASK_I);
}
