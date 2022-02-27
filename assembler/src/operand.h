
#ifndef _OPERAND_H_
#define _OPERAND_H_

namespace assemble
{
	class operand
	{
	public:
		static operand None;
		static operand Literal;
		static operand Address;
		static operand A;
		static operand X;

	private:
		operand(){}

	public:
		operand(const operand& rhs) = default;

		bool operator == (const operand& rhs) const { return this == &rhs; }
		bool operator != (const operand& rhs) const { return !(this == &rhs); }
	};
}

#endif
