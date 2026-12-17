#define GET_BIT(val, n) ((((uint64_t)(val)) >> (n)) & 1U)

#include "arithmetic.c"
#include "logic.c"
#include "shifter.c"
#include "management.c"

/*******************************************************************************
                                Top module
*******************************************************************************/

static void calculate_status_flags(
  const TOP_TYPE_O *alures_i,
  const TOP_OPC_TYPE *opc_i,
  const TOP_TYPE_I *x_i,
  const TOP_TYPE_I *y_i,

  //Output
  logic1 *Cflag_o,
  logic1 *Nflag_o,
  logic1 *Zflag_o,
  logic1 *Vflag_o);

void top(
  //Input
  const TOP_TYPE_I *x_i, // x_i[n-1:0]
  const TOP_TYPE_I *y_i, // y_i[n-1:0]
  const TOP_OPC_TYPE *opc_i,

  //Output
  TOP_TYPE_O *alures_o, // alures_o[n:0]
  logic1 *Cflag_o,
  logic1 *Nflag_o,
  logic1 *Zflag_o,
  logic1 *Vflag_o
) {
  TOP_TYPE_I arithmetic_x_w;
  TOP_TYPE_I arithmetic_y_w;
  TOP_TYPE_O arithmetic_res_w;
  TOP_TYPE_I shifter_x_w;
  TOP_TYPE_I shifter_y_w;
  TOP_TYPE_O shifter_res_w;
  TOP_TYPE_I logic_x_w;
  TOP_TYPE_I logic_y_w;
  TOP_TYPE_O logic_res_w;
  TOP_TYPE_I management_x_w;
  TOP_TYPE_I management_y_w;
  TOP_TYPE_O management_res_w;
  TOP_TYPE_O alures_w;

  // Flow Control: Set submodules input Masks according to the opcode type
  arithmetic_x_w.sig = (opc_i->sig & ALU_MODULE_MASK) == ARITHMETIC_SEL ? TOP_MASK_I : 0;
  arithmetic_y_w.sig = (opc_i->sig & ALU_MODULE_MASK) == ARITHMETIC_SEL ? TOP_MASK_I : 0;
  shifter_x_w.sig = (opc_i->sig & ALU_MODULE_MASK) == SHIFTER_SEL ? TOP_MASK_I : 0;
  shifter_y_w.sig = (opc_i->sig & ALU_MODULE_MASK) == SHIFTER_SEL ? TOP_MASK_I : 0;
  logic_x_w.sig = (opc_i->sig & ALU_MODULE_MASK) == LOGIC_SEL ? TOP_MASK_I : 0;
  logic_y_w.sig = (opc_i->sig & ALU_MODULE_MASK) == LOGIC_SEL ? TOP_MASK_I : 0;
  management_x_w.sig = (opc_i->sig & ALU_MODULE_MASK) == MANAGEMENT_SEL ? TOP_MASK_I : 0;
  management_y_w.sig = (opc_i->sig & ALU_MODULE_MASK) == MANAGEMENT_SEL ? TOP_MASK_I : 0;

  // AND input Masks with the ALU inputs:
  arithmetic_x_w.sig &= x_i->sig;
  arithmetic_y_w.sig &= y_i->sig;
  shifter_x_w.sig &= x_i->sig;
  shifter_y_w.sig &= y_i->sig;
  logic_x_w.sig &= x_i->sig;
  logic_y_w.sig &= y_i->sig;
  management_x_w.sig &= x_i->sig;
  management_y_w.sig &= y_i->sig;

  // Call ALU Submodules, pass the ALU inputs to all of the ALU submodules
  arithmetic(&arithmetic_x_w,
             &arithmetic_y_w,
             opc_i,
             &arithmetic_res_w);
  logic(&logic_x_w,
        &logic_y_w,
        opc_i,
        &logic_res_w);
  shifter(&shifter_x_w,
          &shifter_y_w,
          opc_i,
          &shifter_res_w);
  management(&management_x_w,
             &management_y_w,
             opc_i,
             &management_res_w);

  // Mux the output lines according to opc_i->sig[4:3]
  switch (ALU_MODULE_MASK & opc_i->sig) {
    case ARITHMETIC_SEL:
      alures_w.sig = arithmetic_res_w.sig;
      break;

    case LOGIC_SEL:
      alures_w.sig = logic_res_w.sig;
      break;

    case SHIFTER_SEL:
      alures_w.sig = shifter_res_w.sig;
      break;

    case MANAGEMENT_SEL:
      alures_w.sig = management_res_w.sig;
      break;

    default:
      // In case of wrong submodule mask - return 0
      alures_w.sig = 0;
      break;
  }

  // Set the status lines and output line
  alures_o->sig = alures_w.sig;
  calculate_status_flags(&alures_w, opc_i, x_i, y_i, Cflag_o, Nflag_o, Zflag_o, Vflag_o);
}

// Calculate the status flags according to the boolean formulas presented at the pre.pdf design file
static void calculate_status_flags
(
  //Input
  const TOP_TYPE_O *alures_i,
  const TOP_OPC_TYPE *opc_i,
  const TOP_TYPE_I *x_i,
  const TOP_TYPE_I *y_i,

  //Output
  logic1 *Cflag_o,
  logic1 *Nflag_o,
  logic1 *Zflag_o,
  logic1 *Vflag_o
) {
  /* contain 1 if the opcode is add or subtract, otherwise contain 0 */
  logic1 e_as_v;
  /* sign bit of x, y, and the ALU result */
  logic1 x_sign_v;
  logic1 y_sign_v;
  logic1 r_sign_v;
  /* contain 1 if the opcode is subtract, and contain 0 if the opcode is add */
  logic1 s_v;

  // Calculate carry flag
  Cflag_o->sig = GET_BIT(alures_i->sig, TOP_WIDTH_I);

  // Calculate negative flag
  Nflag_o->sig = GET_BIT(alures_i->sig, TOP_WIDTH_I - 1);

  // Calculate zero flag
  Zflag_o->sig = (alures_i->sig & TOP_MASK_I) == 0;

  // Calculate overflow flag
  e_as_v.sig = ~GET_BIT(opc_i->sig, 1) & ~GET_BIT(opc_i->sig, 2) & GET_BIT(opc_i->sig, 3) & ~GET_BIT(opc_i->sig, 4);
  x_sign_v.sig = GET_BIT(x_i->sig, TOP_WIDTH_I - 1);
  y_sign_v.sig = GET_BIT(y_i->sig, TOP_WIDTH_I - 1);
  r_sign_v.sig = GET_BIT(alures_i->sig, TOP_WIDTH_I - 1);
  s_v.sig = GET_BIT(opc_i->sig, 0);
  /* See the mathematical derivation at pre.pdf file */
  Vflag_o->sig = e_as_v.sig & ~(x_sign_v.sig ^ y_sign_v.sig ^ s_v.sig) & (x_sign_v.sig ^ r_sign_v.sig);
}
