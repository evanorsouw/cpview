
#include <iostream>
#include <cmath>
#include <memory>
#include <string>

#include "adder.h"
#include "wallclock.h"

using namespace sim;

constexpr int sign(int x) noexcept { return (x > 0) - (x < 0); }

adder::adder(const std::string &name, const vector& a, const vector& b, const wire& carryin)
	: component(getSystemAndThrowIfEmpty(a), name, 1, 1 + a.size() * 2, 2 + a.size(), false, process())
{
	if (a.size() != b.size())
		throw std::runtime_error("operand for add must be same size");
	setcin(carryin);
	seta(a);
	setb(b);
}

std::function<void(systemstate*, const componentstate *)> adder::process()
{
	return [](systemstate *sys, const componentstate *comp)
	{
		auto n = (uint32_t)(comp->outputs.size() - 2);
		uint64_t c = sys->wirestates[comp->inputs[0]].get().logicstate();
		uint64_t a = 0;
		uint64_t b = 0;
		uint64_t sum = 0;
		wirestate v;
		for (auto i = n; i-- > 0;)
		{
			auto wa = sys->wirestates[comp->inputs[1 + i]].get().logicstate();
			auto wb = sys->wirestates[comp->inputs[1 + n + i]].get().logicstate();
			if (wa == -1 || wb == -1)
			{
				sum = -1;
				v = wirestate::undefined();
				break;
			}
			a = (a << 1) | wa;
			b = (b << 1) | wb;
		}
		if (sum == 0)
		{
			sum = a + b + c;
			int signbit = 1 << (n - 1);
			int overflow = 
				((a & signbit) == (b & signbit)) &&
				((a & signbit) != (sum & signbit));
			v = wirestate::logicstate(overflow);
		}

		auto nextstable = sys->now + comp->latency + rand() % sys->fluctuation;
		// set all sum bits, use 1 extra bit which represent the carry out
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
		sys->wirestates[comp->outputs[n + 1]].set(v, nextstable);
	};
}
