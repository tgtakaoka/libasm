/*
 * Copyright 2026 Tadashi G. Takaoka
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __LIBASM_TEXT_V850__
#define __LIBASM_TEXT_V850__

#include "text_common.h"

namespace libasm {
namespace text {
namespace v850 {
// clang-format off

extern const char TEXT_V850_LIST[];
extern const char TEXT_CPU_V850[];
extern const char TEXT_CPU_V850E[];
extern const char OPT_BOOL_CANONICAL_IMM[];

using common::TEXT_ADD;
using common::TEXT_ADDI;
using common::TEXT_AND;
using common::TEXT_ANDI;
using common::TEXT_BC;
using common::TEXT_BE;
using common::TEXT_BGE;
using common::TEXT_BGT;
extern const char TEXT_BH[];
using common::TEXT_BL;
using common::TEXT_BLE;
using common::TEXT_BLT;
using common::TEXT_BN;
using common::TEXT_BNC;
using common::TEXT_BNE;
extern const char TEXT_BNH[];
extern const char TEXT_BNL[];
using common::TEXT_BNV;
using common::TEXT_BNZ;
using common::TEXT_BP;
using common::TEXT_BR;
extern const char TEXT_BSA[];
extern const char TEXT_BSH[];
using common::TEXT_BSW;
using common::TEXT_BV;
using common::TEXT_BZ;
extern const char TEXT_CALLT[];
using common::TEXT_CLR1;
extern const char TEXT_CMOV[];
using common::TEXT_CMP;
extern const char TEXT_CTRET[];
using common::TEXT_DI;
extern const char TEXT_DISPOSE[];
using common::TEXT_DIV;
extern const char TEXT_DIVH[];
extern const char TEXT_DIVHU[];
using common::TEXT_DIVU;
using common::TEXT_EI;
using common::TEXT_HALT;
extern const char TEXT_HSW[];
extern const char TEXT_JARL[];
using common::TEXT_JMP;
using common::TEXT_JR;
extern const char TEXT_LDSR[];
extern const char TEXT_LD_B[];
extern const char TEXT_LD_BU[];
extern const char TEXT_LD_H[];
extern const char TEXT_LD_HU[];
extern const char TEXT_LD_W[];
using common::TEXT_MOV;
using common::TEXT_MOVEA;
extern const char TEXT_MOVHI[];
using common::TEXT_MUL;
extern const char TEXT_MULH[];
extern const char TEXT_MULHI[];
using common::TEXT_MULU;
using common::TEXT_NOP;
using common::TEXT_NOT;
using common::TEXT_NOT1;
using common::TEXT_OR;
using common::TEXT_ORI;
extern const char TEXT_PREPARE[];
using common::TEXT_RETI;
using common::TEXT_SAR;
extern const char TEXT_SASF[];
extern const char TEXT_SATADD[];
extern const char TEXT_SATSUB[];
extern const char TEXT_SATSUBI[];
extern const char TEXT_SATSUBR[];
using common::TEXT_SET1;
extern const char TEXT_SETF[];
using common::TEXT_SHL;
using common::TEXT_SHR;
extern const char TEXT_SLD_B[];
extern const char TEXT_SLD_BU[];
extern const char TEXT_SLD_H[];
extern const char TEXT_SLD_HU[];
extern const char TEXT_SLD_W[];
extern const char TEXT_SST_B[];
extern const char TEXT_SST_H[];
extern const char TEXT_SST_W[];
extern const char TEXT_STSR[];
extern const char TEXT_ST_B[];
extern const char TEXT_ST_H[];
extern const char TEXT_ST_W[];
using common::TEXT_SUB;
using common::TEXT_SUBR;
extern const char TEXT_SWITCH[];
extern const char TEXT_SXB[];
extern const char TEXT_SXH[];
using common::TEXT_TRAP;
using common::TEXT_TST;
extern const char TEXT_TST1[];
using common::TEXT_XOR;
using common::TEXT_XORI;
extern const char TEXT_ZXB[];
extern const char TEXT_ZXH[];

extern const char TEXT_REG_CTBP[];
extern const char TEXT_REG_CTPC[];
extern const char TEXT_REG_CTPSW[];
extern const char TEXT_REG_DBPC[];
extern const char TEXT_REG_DBPSW[];
extern const char TEXT_REG_ECR[];
extern const char TEXT_REG_EIPC[];
extern const char TEXT_REG_EIPSW[];
using common::TEXT_REG_EP;
extern const char TEXT_REG_FEPC[];
extern const char TEXT_REG_FEPSW[];
extern const char TEXT_REG_GP[];
extern const char TEXT_REG_LP[];
using common::TEXT_REG_PSW;
using common::TEXT_REG_SP;
using common::TEXT_REG_TP;
extern const char TEXT_REG_ZERO[];

using common::TEXT_CC_C;
using common::TEXT_CC_GE;
using common::TEXT_CC_GT;
extern const char TEXT_CC_H[];
extern const char TEXT_CC_L[];
using common::TEXT_CC_LE;
using common::TEXT_CC_LT;
using common::TEXT_CC_N;
using common::TEXT_CC_NC;
extern const char TEXT_CC_NH[];
extern const char TEXT_CC_NL[];
using common::TEXT_CC_NS;
using common::TEXT_CC_NV;
using common::TEXT_CC_NZ;
using common::TEXT_CC_P;
using common::TEXT_CC_S;
extern const char TEXT_CC_SA[];
using common::TEXT_CC_T;
using common::TEXT_CC_V;
using common::TEXT_CC_Z;

// clang-format on
}  // namespace v850
}  // namespace text
}  // namespace libasm

#endif  // __LIBASM_TEXT_V850__

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
