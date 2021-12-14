
#include "testhelper.h"

std::vector<sim::wirestate> sim::stringToWirestate(std::string states)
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
            expandedStates.push_back(wirestate::low());
            break;
        case 'h':
            expandedStates.push_back(wirestate::high());
            break;
        case 'L':
            expandedStates.push_back(wirestate::low().transitionSet());
            break;
        case 'H':
            expandedStates.push_back(wirestate::high().transitionSet());
            break;
        }
    }
    return expandedStates;
}
