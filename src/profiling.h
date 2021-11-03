/*
 *  Copyright (c) 2020-2021 Xuhpclab. All rights reserved.
 *  Licensed under the MIT License.
 *  See LICENSE file for more information.
 */

#ifndef _PROFILING_H_
#define _PROFILING_H_

#include "drcctlib.h"
#include "instruction.h"
#include "ctxt_container.h"

namespace runtime_profiling {

void
after_ins_exec_callback(Instruction *instr, context_handle_t contxt, uint64_t flagsValue,
                        CtxtContainer *ctxtContainer);

void
before_app_exit(CtxtContainer *ctxtContainer);

}
#endif //_PROFILING_H_