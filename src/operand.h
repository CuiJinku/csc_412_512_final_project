/*
 *  Copyright (c) 2020-2021 Xuhpclab. All rights reserved.
 *  Licensed under the MIT License.
 *  See LICENSE file for more information.
 */

#ifndef _OPERAND_H_
#define _OPERAND_H_

#include <cstdint>
#include "register.h"

namespace runtime_profiling {

typedef enum {
    kRegister,
    kImmediateInt,
    kImmediateFloat,
    kImmediateDouble,
    kMemory,
    kUnsupportOpnd,
    kNullOpnd
} OperandType;

typedef struct _operand {
    OperandType type;
    union {
        /* data */
        uint64_t valueUint;
        int64_t valueInt64;
        int32_t valueInt32;
        int16_t valueInt16;
        int8_t valueInt8;
        float valueFloat;
        double valueDouble;
    } value;
    uint8_t size;
    union {
        void *addr;
        RegisterType regType;
    } options;
} Operand;

// typedef union _ValueCache {
//     /* data */
//     uint64_t uintValue;
//     float floatValue
//     double doubleValue;
// } ValueCache;

// class Operand {
// public:
//     virtual OperandType
//     Type() = 0;
//     virtual void
//     updateValue(ValueCache valueCache)
//     {
//         valueCache_ = valueCache;
//     }
//     virtual ~Operand()
//     {
//     }

// protected:
//     ValueCache valueCache_;
// };

// class ImmedIntOpnd : public Operand {
// public:
//     OperandType
//     Type()
//     {
//         return OperandType::kImmediateInt;
//     }
//     // the core will auto fill 0 before the value if the size of value is less than 64
//     uint64_t
//     getValue()
//     {
//         return valueCache_.uintValue;
//     }
// };

// class ImmedFloatOpnd : public Operand {
// public:
//     OperandType
//     Type()
//     {
//         return OperandType::kImmediateFloat;
//     }
//     float
//     getValue()
//     {
//         return valueCache_.floatValue.value;
//     }
// };

// class ImmedDoubleOpnd : public Operand {
// public:
//     OperandType
//     Type()
//     {
//         return OperandType::kImmediateDouble;
//     }
//     double
//     getValue()
//     {
//         return valueCache_.doubleValue;
//     }
// };

// class RegOpnd : public Operand {
// public:
//     OperandType
//     Type()
//     {
//         return OperandType::kRegister;
//     }

//     void
//     UpdateRegisterType(RegisterType regType)
//     {
//         this->regType_ = regType;
//     }

//     RegisterType
//     getRegisterType()
//     {
//         return regType_;
//     }
//     uint8_t
//     getRefSize()
//     {
//         return refSize_;
//     }
//     // this function will return undecoded value, the client need to handle the real
//     value
//     // of negative number
//     uint64_t
//     getValue()
//     {
//         return (valueCache_.uintValue << (64 - refSize_)) >> (64 - refSize_);
//     }

// private:
//     RegisterType regType_;
//     uint8_t refSize_;
// };

// class MemOpnd : public Operand {
// public:
//     OperandType
//     Type()
//     {
//         return OperandType::kMemory;
//     }

//     uint8_t
//     getRefSize()
//     {
//         return refSize_;
//     }

//     uint64_t
//     getValue()
//     {
//         return (valueCache_.uintValue << (64 - refSize_)) >> (64 - refSize_);
//     }

// private:
//     uint8_t refSize_;
// };

}

#endif //_OPERAND_H_