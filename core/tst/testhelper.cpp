
#include "testhelper.h"
#include "wirestate.h"

//std::vector<sim::wirestate> sim::stringToWirestate(std::string states, bool invert)
//{
//    std::vector<wirestate> expandedStates;
//    for (auto it = states.begin(); it != states.end(); ++it)
//    {
//        switch (*it)
//        {
//        case '?':
//            expandedStates.push_back(wirestate::undefined());
//            break;
//        case 'x':
//            expandedStates.push_back(wirestate::shorted());
//            break;
//        case '-':
//            expandedStates.push_back(wirestate::open());
//            break;
//        case 'l':
//            expandedStates.push_back(invert ? wirestate::high() : wirestate::low());
//            break;
//        case 'h':
//            expandedStates.push_back(invert ? wirestate::low() : wirestate::high());
//            break;
//        case 'L':
//            expandedStates.push_back((invert ? wirestate::high() : wirestate::low()).transitionSet());
//            break;
//        case 'H':
//            expandedStates.push_back((invert ? wirestate::low() : wirestate::high()).transitionSet());
//            break;
//        }
//    }
//    return expandedStates;
//}

std::string sim::wirestateToString(std::vector<sim::wirestate> wirestates, bool invert)
{
    std::string states;
    for (auto it = wirestates.rbegin(); it != wirestates.rend(); ++it)
    {
        if (!invert && it->isLogicLow())
            states += it->isFalling() ? "L" : "l";
        else if (invert && it->isLogicHigh())
            states += it->isRising() ? "L" : "l";
        else if (!invert && it->isLogicHigh())
            states += it->isRising() ? "H" : "h";
        else if (invert && it->isLogicLow())
            states += it->isFalling() ? "H" : "h";
        else if (it->isShort())
            states += "x";
        else if (it->isOpen())
            states += "-";
        else if (it->isLogicUndefined())
            states += "?";
    }
    return states;
}

sim::vector sim::stringToVector(sim::system sys, std::string wireStates)
{
    sim::vector v(sys, 0);

    for (auto i=wireStates.size(); i-- > 0;)
    {
        switch (wireStates[i])
        {
        case 'x':
            v = v.append(sys.undefined());
            break;
        case 'l':
        case 'L':
            v = v.append(sys.low());
            break;
        case 'h':
        case 'H':
            v = v.append(sys.high());
            break;
        }
    }
    return v;
}

std::string sim::vectorToString(sim::vector v)
{
    std::string s;

    for (auto i = v.size(); i-- > 0; )
    {
        auto state = v[i].state();
        if (state.isLogicUndefined())
            s = s + "x";
        else if (state.isLogicHigh())
            s = s + (state.isActive() ? "H" : "h");
        else
            s = s + (state.isActive() ? "L" : "l");
    }
    return s;
}
