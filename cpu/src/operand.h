
#ifndef _OPERAND_H_
#define _OPERAND_H_

namespace cpview
{
	enum class operand
	{
		None,
		X,
		A,
		Literal,
		Indexed,
		Absolute,
		IndirectIndexed,
		IndexedIndirect,
		Indirect,
		PCRelative,
	};
}

#endif
