
#ifndef _ADDRESSINGMODE_H_
#define _ADDRESSINGMODE_H_

namespace assemble
{
	class addressingMode
	{
	public:
		static addressingMode Implied;
		static addressingMode Literal;
		static addressingMode Address;
		static addressingMode PCRelative;

		int _size;

	private:
		addressingMode(int size) : _size(size) {}

	public:
		addressingMode(const addressingMode& rhs) = default;

		bool operator ==(const addressingMode& rhs) const { return this == &rhs; }
		bool operator !=(const addressingMode& rhs) const { return !(this == &rhs); }

		int instructionSize() const { return _size; }
	};
}

#endif
