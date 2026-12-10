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

#include "text_v850.h"

namespace libasm {
namespace text {
namespace v850 {
// clang-format off

constexpr char TEXT_V850_LIST[] = "V850, V850E";
constexpr char TEXT_CPU_V850[]  = "V850";
constexpr char TEXT_CPU_V850E[] = "V850E";
constexpr char OPT_BOOL_CANONICAL_IMM[] = "canonical-imm";

// constexpr char TEXT_ADD[]  = "ADD";
// constexpr char TEXT_ADDI[] = "ADDI";
// constexpr char TEXT_AND[]  = "AND";
// constexpr char TEXT_ANDI[] = "ANDI";
// constexpr char TEXT_BC[] = "BC";
// constexpr char TEXT_BE[]   = "BE";
// constexpr char TEXT_BGE[]  = "BGE";
// constexpr char TEXT_BGT[]  = "BGT";
constexpr char TEXT_BH[]   = "BH";
// constexpr char TEXT_BL[]   = "BL";
// constexpr char TEXT_BLE[]  = "BLE";
// constexpr char TEXT_BLT[]  = "BLT";
// constexpr char TEXT_BN[]   = "BN";
// constexpr char TEXT_BNC[] = "BNC";
// constexpr char TEXT_BNE[]  = "BNE";
constexpr char TEXT_BNH[]  = "BNH";
constexpr char TEXT_BNL[]  = "BNL";
// constexpr char TEXT_BNV[]  = "BNV";
// constexpr char TEXT_BNZ[] = "BNZ";
// constexpr char TEXT_BP[]   = "BP";
// constexpr char TEXT_BR[]   = "BR";
constexpr char TEXT_BSA[]  = "BSA";
constexpr char TEXT_BSH[] = "BSH";
// constexpr char TEXT_BSW[] = "BSW";
// constexpr char TEXT_BV[]   = "BV";
// constexpr char TEXT_BZ[] = "BZ";
constexpr char TEXT_CALLT[] = "CALLT";
// constexpr char TEXT_CLR1[] = "CLR1";
constexpr char TEXT_CMOV[] = "CMOV";
// constexpr char TEXT_CMP[]  = "CMP";
constexpr char TEXT_CTRET[] = "CTRET";
// constexpr char TEXT_DI[]   = "DI";
constexpr char TEXT_DISPOSE[] = "DISPOSE";
// constexpr char TEXT_DIV[] = "DIV";
constexpr char TEXT_DIVH[] = "DIVH";
constexpr char TEXT_DIVHU[] = "DIVHU";
// constexpr char TEXT_DIVU[] = "DIVU";
// constexpr char TEXT_EI[]   = "EI";
// constexpr char TEXT_HALT[] = "HALT";
constexpr char TEXT_HSW[] = "HSW";
constexpr char TEXT_JARL[] = "JARL";
// constexpr char TEXT_JMP[]  = "JMP";
// constexpr char TEXT_JR[]   = "JR";
constexpr char TEXT_LDSR[] = "LDSR";
constexpr char TEXT_LD_B[] = "LD.B";
constexpr char TEXT_LD_BU[] = "LD.BU";
constexpr char TEXT_LD_H[] = "LD.H";
constexpr char TEXT_LD_HU[] = "LD.HU";
constexpr char TEXT_LD_W[] = "LD.W";
// constexpr char TEXT_MOV[]  = "MOV";
// constexpr char TEXT_MOVEA[] = "MOVEA";
constexpr char TEXT_MOVHI[] = "MOVHI";
// constexpr char TEXT_MUL[] = "MUL";
constexpr char TEXT_MULH[] = "MULH";
constexpr char TEXT_MULHI[] = "MULHI";
// constexpr char TEXT_MULU[] = "MULU";
// constexpr char TEXT_NOP[]  = "NOP";
// constexpr char TEXT_NOT[]  = "NOT";
// constexpr char TEXT_NOT1[] = "NOT1";
// constexpr char TEXT_OR[]   = "OR";
// constexpr char TEXT_ORI[]  = "ORI";
constexpr char TEXT_PREPARE[] = "PREPARE";
// constexpr char TEXT_RETI[] = "RETI";
// constexpr char TEXT_SAR[]  = "SAR";
constexpr char TEXT_SASF[] = "SASF";
constexpr char TEXT_SATADD[] = "SATADD";
constexpr char TEXT_SATSUB[] = "SATSUB";
constexpr char TEXT_SATSUBI[] = "SATSUBI";
constexpr char TEXT_SATSUBR[] = "SATSUBR";
// constexpr char TEXT_SET1[] = "SET1";
constexpr char TEXT_SETF[] = "SETF";
// constexpr char TEXT_SHL[]  = "SHL";
// constexpr char TEXT_SHR[]  = "SHR";
constexpr char TEXT_SLD_B[] = "SLD.B";
constexpr char TEXT_SLD_BU[] = "SLD.BU";
constexpr char TEXT_SLD_H[] = "SLD.H";
constexpr char TEXT_SLD_HU[] = "SLD.HU";
constexpr char TEXT_SLD_W[] = "SLD.W";
constexpr char TEXT_SST_B[] = "SST.B";
constexpr char TEXT_SST_H[] = "SST.H";
constexpr char TEXT_SST_W[] = "SST.W";
constexpr char TEXT_STSR[] = "STSR";
constexpr char TEXT_ST_B[] = "ST.B";
constexpr char TEXT_ST_H[] = "ST.H";
constexpr char TEXT_ST_W[] = "ST.W";
// constexpr char TEXT_SUB[]  = "SUB";
// constexpr char TEXT_SUBR[] = "SUBR";
constexpr char TEXT_SWITCH[] = "SWITCH";
constexpr char TEXT_SXB[] = "SXB";
constexpr char TEXT_SXH[] = "SXH";
// constexpr char TEXT_TRAP[] = "TRAP";
// constexpr char TEXT_TST[]  = "TST";
constexpr char TEXT_TST1[] = "TST1";
// constexpr char TEXT_XOR[]  = "XOR";
// constexpr char TEXT_XORI[] = "XORI";
constexpr char TEXT_ZXB[] = "ZXB";
constexpr char TEXT_ZXH[] = "ZXH";

constexpr char TEXT_REG_CTBP[] = "CTBP";
constexpr char TEXT_REG_CTPC[] = "CTPC";
constexpr char TEXT_REG_CTPSW[] = "CTPSW";
constexpr char TEXT_REG_DBPC[] = "DBPC";
constexpr char TEXT_REG_DBPSW[] = "DBPSW";
constexpr char TEXT_REG_ECR[] = "ECR";
constexpr char TEXT_REG_EIPC[] = "EIPC";
constexpr char TEXT_REG_EIPSW[] = "EIPSW";
// constexpr char TEXT_REG_EP[] = "EP";
constexpr char TEXT_REG_FEPC[] = "FEPC";
constexpr char TEXT_REG_FEPSW[] = "FEPSW";
constexpr char TEXT_REG_GP[] = "GP";
constexpr char TEXT_REG_LP[] = "LP";
// constexpr char TEXT_REG_PSW[] = "PSW";
// constexpr char TEXT_REG_SP[] = "SP";
// constexpr char TEXT_REG_TP[] = "TP";
constexpr char TEXT_REG_ZERO[] = "ZERO";

// constexpr char TEXT_CC_C[] = "C";
// constexpr char TEXT_CC_GE[] = "GE";
// constexpr char TEXT_CC_GT[] = "GT";
constexpr char TEXT_CC_H[] = "H";
constexpr char TEXT_CC_L[] = "L";
// constexpr char TEXT_CC_LE[] = "LE";
// constexpr char TEXT_CC_LT[] = "LT";
// constexpr char TEXT_CC_N[] = "N";
// constexpr char TEXT_CC_NC[] = "NC";
constexpr char TEXT_CC_NH[] = "NH";
constexpr char TEXT_CC_NL[] = "NL";
// constexpr char TEXT_CC_NS[] = "NS";
// constexpr char TEXT_CC_NV[] = "NV";
// constexpr char TEXT_CC_NZ[] = "NZ";
// constexpr char TEXT_CC_P[] = "P";
// constexpr char TEXT_CC_S[] = "S";
constexpr char TEXT_CC_SA[] = "SA";
// constexpr char TEXT_CC_T[] = "T";
// constexpr char TEXT_CC_V[] = "V";
// constexpr char TEXT_CC_Z[] = "Z";

// clang-format on
}  // namespace v850
}  // namespace text
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
