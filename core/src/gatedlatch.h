
#ifndef _GATEDLATCH_H_
#define _GATEDLATCH_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	class gatedlatch : public component
	{
	public:
		gatedlatch(const gatedlatch& rhs) = default;
		gatedlatch(const system& sys, uint32_t n) : gatedlatch(sys, "", n) {}
		gatedlatch(const system& sys, const std::string& name, uint32_t n) : gatedlatch(name, n, sys.undefined(), sys.undefined()) {}
		gatedlatch(uint32_t n, const wire& enable, const wire& reset) : gatedlatch("", n, enable, reset) {}
		gatedlatch(const std::string& name, uint32_t n, const wire& enable, const wire& reset) : gatedlatch(name, sim::vector(enable.getsystem(), n), enable, reset) {}
		gatedlatch(const vector& inputs) : gatedlatch("", inputs, inputs.getsystem().undefined(), inputs.getsystem().undefined()) {}
		gatedlatch(const std::string& name, const vector& inputs) : gatedlatch(name, inputs, inputs.getsystem().undefined(), inputs.getsystem().undefined()) {}
		gatedlatch(const vector& inputs, const wire& enable, const wire& reset) : gatedlatch("", inputs, enable, reset) {}
		gatedlatch(const std::string& name, const vector& inputs, const wire& enable, const wire& reset);

		gatedlatch& operator =(const vector& rhs) { return setin(rhs); }

		gatedlatch& setin(const vector& inputs);
		vector getin() const { return getinputvector(2, getnoutputs()); }

		gatedlatch& setenable(const wire& enable);
		wire getenable() const { return getinput(0); }
		gatedlatch& setreset(const wire& reset);
		wire getreset() const { return getinput(1); }

		vector q() const { return getoutputvector(0, getnoutputs()); }
		operator vector() const { return q(); }

	private:
		std::function<void(systemstate*, const componentstate*)> process();
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::gatedlatch& rhs)
{
	s << rhs.q();
	return s;
}

#endif
