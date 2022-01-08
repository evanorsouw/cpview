
#ifndef _MICROCODE_H_
#define _MICROCODE_H_

#include <iostream>
#include <string>

#include "part.h"
#include "vector.h"

namespace sim
{
	class microcode : public part
	{
	private:
		vector _decoded;

	public:
		microcode(const microcode& rhs) = default;
		microcode(vector instruction);

		vector decoded() const { return _decoded; }

		vector seladdr() const { return _decoded.sub(0, 2); }
		vector seladd1() const { return _decoded.sub(2, 2); }
		vector seladd2() const { return _decoded.sub(4, 2); }
		wire selalua() const { return _decoded[6]; }
		vector selalub() const { return _decoded.sub(7, 2); }
		vector func() const { return _decoded.sub(9, 4); }
		wire aluoe() const { return _decoded[13]; }
		wire enclkpc() const { return _decoded[14]; }
		wire enclksp() const { return _decoded[15]; }
		wire enclktmpl() const { return _decoded[16]; }
		wire enclktmph() const { return _decoded[17]; }
		wire enclkx() const { return _decoded[18]; }
		wire enclka() const { return _decoded[19]; }
		wire enclkins() const { return _decoded[20]; }
	};
}

#endif
