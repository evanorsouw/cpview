
#ifndef _ADDER_H_
#define _ADDER_H_

#include <iostream>
#include <memory>
#include <string>

#include "component.h"
#include "wallclock.h"

namespace sim
{
	class system;

	/** 
	  * Implements an n-bit adder with carry-in and carry-out support.
	  * 
	  * internal component storage:
	  * inputs: (2n+1): carryin, vector-a[n-1:0], vector-b[n-1:0]
	  * outputs: (n+1): vector-q,carryout
	  */
	class adder : public component
	{
	public:
		adder(const adder& rhs) = default;
		adder(system sys, uint32_t width) : adder(sys, "", width) {}
		adder(system sys, const std::string name, uint32_t width) : adder(name, vector(sys, width), vector(sys, width)) {}
		adder(const sim::vector a, const sim::vector b) : adder("", a, b) {}
		adder(const std::string name, const sim::vector a, const sim::vector b) : adder(name, a, b, sim::system(getSystemAndThrowIfEmpty(a)).low()) {}
		adder(const sim::vector a, const sim::vector b, const sim::wire carryin) : adder("", a, b, carryin) {}
		adder(const std::string name, const sim::vector a, const sim::vector b, const sim::wire carryin) : component(getSystemAndThrowIfEmpty(a), sim::simtype::adder, name, 1, 1 + a.size() * 2, 1 + a.size(), process())
		{
			setcin(carryin);
			seta(a);
			setb(b);
		}

		adder& setcin(const wire cin) { setinput(0, cin);  return *this; }
		wire getcin() const { return getinput(0); }
		adder& seta(const vector a) { setinputs(1, a);  return *this; }
		vector geta() const { return getinputvector(1, getnoutputs()-1); }
		adder& setb(const vector b) { setinputs(getnoutputs(), b);  return *this; }
		vector getb() const { return getinputvector(getnoutputs(), getnoutputs()-1); }

		operator vector() const { return q(); }
		operator wire() const { return cout(); }

		vector q() const { return getoutputvector(0, getnoutputs()-1); }
		wire cout() const { return getoutput(getnoutputs()-1); }

	private:
		std::function<void(std::shared_ptr<systemstate>, std::shared_ptr<componentstate>)> process()
		{
			return [](std::shared_ptr<systemstate> sys, std::shared_ptr<componentstate> comp)
			{
				auto n = (uint32_t)(comp->outputs.size() - 1);
				uint64_t c = sys->wirestates[comp->inputs[0]].get().logicstate();
				uint64_t a = 0;
				uint64_t b = 0;
				uint64_t sum = 0;
				for (auto i = n; i-- > 0;)
				{
					auto wa = sys->wirestates[comp->inputs[1 + i]].get().logicstate();
					auto wb = sys->wirestates[comp->inputs[1 + n + i]].get().logicstate();
					if (wa == -1 || wb == -1)
					{
						sum = -1;
						break;
					}
					a = (a << 1) | wa;
					b = (b << 1) | wb;
				}
				if (sum == 0)
				{
					sum = a + b + c;
				}

				auto nextstable = sys->now + comp->latency + (uint32_t)(rand() % sys->fluctuation);
				for (auto i = 0u; i < (n + 1); i++)
				{
					auto nextstate = sys->wirestates[(sum & 1)].get();
					if (sum == -1)
					{
						nextstate = sys->wirestates[2].get();
					}
					else
					{
						sum >>= 1;
					}
					auto state = sys->wirestates[comp->outputs[i]];
					if (state.get().logicstate() != nextstate.logicstate())
					{
						state.set(nextstate, nextstable);
					}
				}
			};
		}
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::adder& rhs)
{
	return s << rhs.q() << "," << rhs.cout();
}

#endif
