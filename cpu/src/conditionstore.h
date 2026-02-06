#ifndef _CONDITIONSTORE_H_
#define _CONDITIONSTORE_H_

#include "digitalsim.h"
#include "ucode.h"
#include "part.h"

namespace cpview
{
    /* @brief class representing the conditions that can be used 
     * in instructions to perform condition actions (typically branching).
     * This class contains the logic to take status-flags from the CPU
     * and using the select from the ucode, come to a 1 bit conclusion
     * if the selected condition it true or not.
     * The following conditions are recognized:
     * 0 - always false
     * 1 - Z (zero)
     * 2 - !Z (not zero)
     * 3 - N (negative)
     * 4 - !N (positive)
     * 5 - C (carry)
     * 6 - !C (no carry)
     * 7 - V (overflow)
     * 8 - !V (no overflow)
     * 9 - I (interrupt pending)
     * A - !I (no interrupt pending)
     * B -
     * C -
     * D -
     * E -
     * F -
     */
    class conditionstore : public sim::part
    {
    private:
        sim::vectorconnector _flags;
        sim::vectorconnector _ucond;
        sim::mux _condition;

    public:
       conditionstore(const sim::system& sys)
            : part(sys.state(), "", "cond-store")
            ,  _flags(sys, 8)
            , _ucond(sys, 4)
            , _condition(_ucond, 1)
        {
            auto z = _flags[0];
            auto n = _flags[1];
            auto c = _flags[2];
            auto v = _flags[3];
            auto i = _flags[4];

            _condition.setin(0, low());
            _condition.setin(1, z);
            _condition.setin(2, !z);
            _condition.setin(3, n);
            _condition.setin(4, !n);
            _condition.setin(5, c);
            _condition.setin(6, !c);
            _condition.setin(7, v);
            _condition.setin(8, !v);
            _condition.setin(9, i);
            _condition.setin(10, !i);
        }

        /* @return the actual condition state based on flags and select */
        sim::wire q() const { return _condition.q()[0]; }

        /* @brief connect the flags from the CPU
         * @param flags the flags register from the CPU, only bit 0:4 are used.
         * @return this for chaining
         */
        conditionstore& setflags(const sim::vector& flags) { _flags = flags; return *this; }

        /* @brief connect the condition index
         * @param select the 4-bit condition selection bits from the ucode
         * @return this for chaining
         */
        conditionstore& setucondition(const sim::vector& ucond) { _ucond = ucond; return *this; }
    };
};

#endif
