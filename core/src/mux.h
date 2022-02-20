
#ifndef _MUX_H_
#define _MUX_H_

#include <iostream>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	class mux : public component
	{
	public:
		struct muxdata {
			uint32_t nselector;
		};
	public:
		mux(const mux& rhs) = default;

		mux(system& sys, uint32_t n, uint32_t nselector) : mux(sys, "", n, nselector) {}
		mux(system& sys, const std::string& name, uint32_t n, uint32_t nselector);
		mux(const wire& selector, const vector& input0, const vector& input1) : mux("", selector, { input0, input1 }) {}
		mux(const std::string& name, const wire& selector, const vector& input0, const vector& input1) : mux(name, selector, { input0, input1 }) {}
		mux(const vector& selector, const vector& input0, const vector& input1) : mux("", selector, { input0, input1 }) {}
		mux(const std::string& name, const vector& selector, const vector& input0, const vector& input1) : mux(name, selector, { input0, input1 }) {}
		mux(const vector& selector, const vector& input0, const vector& input1, const vector& input2, const vector& input3) : mux("", selector, { input0, input1, input2,input3 }) {}
		mux(const std::string& name, const vector& selector, const vector& input0, const vector& input1, const vector& input2, const vector& input3) : mux(name, selector, { input0, input1, input2,input3 }) {}
		mux(const wire& selector, std::initializer_list<vector>& inputs) : mux("", vector(selector), inputs) {}
		mux(const std::string& name, const wire& selector, std::initializer_list<vector>& inputs) : mux(name, vector(selector), inputs) {}
		mux(const vector& selector, const std::initializer_list<vector>& inputs) : mux("", selector, inputs) {}
		mux(const std::string& name, const vector& selector, const std::initializer_list<vector>& inputs);

		mux& setin(uint32_t idx, const vector& inputs);
		vector getin(uint32_t idx) const { return getinputvector(idx * getnoutputs(), getnoutputs()); }
		mux& setsel(const vector& selector);
		vector getsel() const { return getinputvector(0, getcompdata<muxdata>()->nselector); }

		vector q() const { return getoutputvector(0, getnoutputs()); }

		operator vector() const { return q(); }

	private:
		std::function<void(systemstate*, const componentstate*)> process();
		uint32_t getMuxWidth(const std::initializer_list<vector>& inputs);
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::mux & rhs)
{
	auto q = rhs.q();
	for (auto i = rhs.getnoutputs(); i-->0; )
	{
		s << q[i];
	}
	return s;
}

#endif
