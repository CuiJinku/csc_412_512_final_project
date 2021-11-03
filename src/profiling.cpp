
#include <iostream>
#include <bitset>
#include "profiling.h"
#include "drcctlib_vscodeex_format.h"

using namespace std;
using namespace DrCCTProf;

namespace runtime_profiling {

void
after_ins_exec_callback(Instruction *instr, context_handle_t contxt, uint64_t flagsValue, CtxtContainer* ctxtContainer)
{
    // add: Destination = Destination + Source
    if (instr->getOperatorType() == OperatorType::kOPadd) {
        Operand srcOpnd0 = instr->getSrcOperand(0);
        Operand srcOpnd1 = instr->getSrcOperand(1);
        Operand disOpnd = instr->getDisOperand(0);

        if (srcOpnd0.size == 4 && srcOpnd1.size == 4 &&
            disOpnd.size == 4) {
            ctxtContainer->addCtxt(contxt);
            std::bitset<64> bitFlagsValue(flagsValue);
            cout<<bitFlagsValue<<":";
            cout << "ip(" << instr->ip << ")"
                    << "add " << srcOpnd0.value.valueInt32 << " "
                    << srcOpnd1.value.valueInt32 << " -> " << disOpnd.value.valueInt32
                    << endl;
        }
    }

    // sub: Destination = Destination - Source
    if (instr->getOperatorType() == OperatorType::kOPsub) {
        Operand srcOpnd0 = instr->getSrcOperand(0);
        Operand srcOpnd1 = instr->getSrcOperand(1);
        Operand disOpnd = instr->getDisOperand(0);

        if (srcOpnd0.size == 4 && srcOpnd1.size == 4 &&
            disOpnd.size == 4) {
            ctxtContainer->addCtxt(contxt);
            std::bitset<64> bitFlagsValue(flagsValue);
            cout<<bitFlagsValue<<":";
            cout << "ip(" << instr->ip << ")"
                    << "sub " << srcOpnd0.value.valueInt32 << " "
                    << srcOpnd1.value.valueInt32 << " -> " << disOpnd.value.valueInt32
                    << endl;
        }
    }
    
    // shl: Destination = Destination << Source
    if (instr->getOperatorType() == OperatorType::kOPshl) {
        Operand srcOpnd0 = instr->getSrcOperand(0);
        Operand srcOpnd1 = instr->getSrcOperand(1);
        Operand disOpnd = instr->getDisOperand(0);

        if (srcOpnd0.size == 4 && srcOpnd1.size == 1 &&
            disOpnd.size == 4) {
            ctxtContainer->addCtxt(contxt);
            std::bitset<64> bitFlagsValue(flagsValue);
            cout<<bitFlagsValue<<":";
            cout << "ip(" << instr->ip << ")"
                    << "shl " << srcOpnd0.value.valueInt32 << " "
                    << static_cast<int16_t>(srcOpnd1.value.valueInt8) << " -> " << disOpnd.value.valueInt32
                    << endl;
        }
    }
}

void
before_app_exit(CtxtContainer *ctxtContainer){
    Profile::profile_t* profile = new Profile::profile_t();
    profile->add_metric_type(1, "", "integer overflow occurrence");

    std::vector<context_handle_t> list = ctxtContainer->getCtxtList();
    for (size_t i = 0; i < list.size(); i++) {
        inner_context_t* cur_ctxt = drcctlib_get_full_cct(list[i]);
        profile->add_sample(cur_ctxt)->append_metirc((uint64_t)1);
        drcctlib_free_full_cct(cur_ctxt);
    }
    profile->serialize_to_file("integer-overflow-profile.drcctprof");
    delete profile;
}

}