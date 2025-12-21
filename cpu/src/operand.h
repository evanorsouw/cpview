
#ifndef _OPERAND_H_
#define _OPERAND_H_

namespace cpview
{
	enum class operand
	{
		None,
		Flags,
		A,					// A
		X,					// X
		Y,					// Y
		Immediate,			// #<byte>
		IndexedX,				
		IndexedY,
		Absolute,			// 
		IndirectIndexedX,
		IndirectIndexedY,
		IndexedXIndirect,
		IndexedYIndirect,
		Indirect,
		PCRelative,
		SPRelative,
		SPIndexedX,
		SPIndexedY
	};
}

#endif
