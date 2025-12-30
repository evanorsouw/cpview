#ifndef _OPERAND_H_
#define _OPERAND_H_

namespace assembler
{

enum class OperandType
{
    None,
    Immediate,
    Register,
    Direct,                 // $1000
    DirectIndexed,          // $1000+x
    Indirect,               // [$1000]
    IndirectIndexed,        // [$1000]+x
    IndexedIndirect         // [$1000+x]
};

enum class OffsetRegister
{
    None, X, Y
};

class Operand
{
private:
    OperandType _type;

public:
    Operand() : _type(OperandType::None) {}
    Operand(OperandType type) : _type(type) {}

    OperandType type() const { return _type; }
};

}

#endif

