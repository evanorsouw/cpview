
#include "testhelper.h"
#include "wirestate.h"

std::vector<sim::wirestate> sim::stringToWirestate(std::string states, bool invert)
{
    std::vector<wirestate> expandedStates;
    for (auto it = states.begin(); it != states.end(); ++it)
    {
        switch (*it)
        {
        case 'x':
            expandedStates.push_back(wirestate::undefined());
            break;
        case 'l':
            expandedStates.push_back(invert ? wirestate::high() : wirestate::low());
            break;
        case 'h':
            expandedStates.push_back(invert ? wirestate::low() : wirestate::high());
            break;
        case 'L':
            expandedStates.push_back((invert ? wirestate::high() : wirestate::low()).transitionSet());
            break;
        case 'H':
            expandedStates.push_back((invert ? wirestate::low() : wirestate::high()).transitionSet());
            break;
        }
    }
    return expandedStates;
}

sim::vector sim::stringToVector(sim::system sys, std::string wireStates)
{
    sim::vector v(sys, (uint32_t)wireStates.size());

    for (auto i=0u; i<wireStates.size(); ++i)
    {
        switch (wireStates[i])
        {
        case 'x':
            v[i] = sys.undefined();
            break;
        case 'l':
        case 'L':
            v[i] = sys.low();
            break;
        case 'h':
        case 'H':
            v[i] = sys.high();
            break;
        }
    }
    return v;
}

std::string sim::vectorToString(sim::vector v)
{
    std::string s;

    for (auto i = 0u; i < v.size(); ++i)
    {
        auto state = v[i].state();
        if (state.isUndefined())
            s = s + "x";
        else if (state.isHigh())
            s = s + (state.isActive() ? "H" : "h");
        else
            s = s + (state.isActive() ? "L" : "l");
    }
    return s;
}
