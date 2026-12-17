#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef GENERIC_H
#include "../header/generic.h"
#endif

#ifndef GET_NIBBLE
#define GET_NIBBLE(val, i) (((uint64_t)(val)) >> ((i) * 4)) & 0xF
#endif

#define NIBBLE_BITS (4)

void mergehn(
	//Input
  const TOP_TYPE_I*    	  x_i,      // x_i[n-1:0]
  const TOP_TYPE_I*    	  y_i,      // y_i[n-1:0]
	
	//Output
  TOP_TYPE_O*         	  res_o     // res_o[n:0], carry=res_o[n]=0
);

void management(
	//Input
  const TOP_TYPE_I*    	  x_i,      // x_i[n-1:0]
  const TOP_TYPE_I*    	  y_i,      // y_i[n-1:0]
  const TOP_OPC_TYPE*     opc_i,
	
	//Output
  TOP_TYPE_O*         	  res_o     // res_o[n:0], carry=res_o[n]=0
)
{   
    switch (opc_i->sig)
    {
    case MERGEHN:
        mergehn(x_i, y_i, res_o);
        break;
    
    default:
        res_o->sig = 0;
        break;
    }
}

void mergehn(
	//Input
  const TOP_TYPE_I*    	  x_i,      // x_i[n-1:0]
  const TOP_TYPE_I*    	  y_i,      // y_i[n-1:0]
	
	//Output
  TOP_TYPE_O*         	  res_o     // res_o[n:0], carry=res_o[n]=0
)
{
    uint8_t num_of_nibbles_v = TOP_WIDTH_I / NIBBLE_BITS;
    TOP_TYPE_I y_nibble_w = { .sig = 0 };
    TOP_TYPE_I x_nibble_w = { .sig = 0 };
    TOP_TYPE_O res_w = { .sig = 0 };

    for (uint8_t index_v = num_of_nibbles_v - 1; index_v >= (num_of_nibbles_v / 2); index_v--){
        y_nibble_w.sig = GET_NIBBLE(y_i->sig, index_v);
        x_nibble_w.sig = GET_NIBBLE(x_i->sig, index_v);
        res_w.sig = (res_w.sig << (2 * NIBBLE_BITS)) |  (y_nibble_w.sig << NIBBLE_BITS) | x_nibble_w.sig;
    }

    res_o->sig = res_w.sig;
}
