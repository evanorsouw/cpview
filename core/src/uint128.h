
#ifndef _UINT128_H_
#define _UINT128_H_

#include <cstdint>
#include <iomanip>
#include <ostream>
#include <sstream>

namespace sim
{
    class uint128_t
    {
    private:
        uint64_t _w0;
        uint64_t _w1;

    public:
        uint128_t(const uint128_t& rhs) = default;
        uint128_t() : uint128_t(0) {}
        uint128_t(int w0) { _w0 = w0; _w1 = (w0 < 0 ? -1 : 0); }
        uint128_t(uint8_t w0) : _w0(w0), _w1(0) {}
        uint128_t(uint16_t w0) : _w0(w0), _w1(0) {}
        uint128_t(uint32_t w0) : _w0(w0), _w1(0) {}
        uint128_t(uint64_t w0) : _w0(w0), _w1(0) {}
        uint128_t(uint64_t w1, uint64_t w0) : _w0(w0), _w1(w1) {}

        friend uint128_t operator&(const uint128_t& a, const uint128_t& b) { return uint128_t(a._w1 & b._w1, a._w0 & b._w0); }
        friend uint128_t operator|(const uint128_t& a, const uint128_t& b) { return uint128_t(a._w1 | b._w1, a._w0 | b._w0); }
        friend uint128_t operator^(const uint128_t& a, const uint128_t& b) { return uint128_t(a._w1 ^ b._w1, a._w0 ^ b._w0); }
        friend uint128_t operator<<(const uint128_t& a, int b) { return a.shiftleft(b); }
        friend uint128_t operator>>(const uint128_t& a, int b) { return a.shiftright(b); }
        friend bool operator==(const uint128_t& a, uint128_t b) { return a._w1 == b._w1 && a._w0 == b._w0; }
        friend bool operator!=(const uint128_t& a, uint128_t b) { return !(a == b); }
        friend bool operator>(const uint128_t& a, uint128_t b) { return a._w1 > b._w1 ? true : ((a._w1 < b._w1) ? false : a._w0 > b._w0); }
        friend bool operator>=(const uint128_t& a, uint128_t b) { return a._w1 < b._w1 ? false : (a._w1 > b._w1) ? true : a._w0 >= b._w0; }
        friend bool operator<(const uint128_t& a, uint128_t b) { return a._w1 < b._w1 ? true : ((a._w1 > b._w1) ? false : a._w0 < b._w0); }
        friend bool operator<=(const uint128_t& a, uint128_t b) { return a._w1 > b._w1 ? false : (a._w1 < b._w1) ? true : a._w0 <= b._w0; }
        friend uint128_t operator~(const uint128_t& a) { return uint128_t(~a._w1, ~a._w0); }

        uint128_t& operator&=(const uint128_t& rhs) { *this = *this & rhs; return *this; }
        uint128_t& operator|=(const uint128_t& rhs) { *this = *this | rhs; return *this; }
        uint128_t& operator^=(const uint128_t& rhs) { *this = *this ^ rhs; return *this; }
        uint128_t& operator>>=(int shift) { *this = this->shiftright(shift); return *this; }
        uint128_t& operator<<=(int shift) { *this = this->shiftleft(shift); return *this; }

        explicit operator bool() const { return _w1 != 0 || _w0 != 0; }
        explicit operator uint64_t() const { return _w0; }
        explicit operator int64_t() const { return _w0; }
        explicit operator uint32_t() const { return static_cast<uint32_t>(_w0); }
        explicit operator uint16_t() const { return static_cast<uint16_t>(_w0); }
        explicit operator uint8_t() const { return static_cast<uint8_t>(_w0); }

    private:
        uint128_t shiftleft(int shift) const
        {
            if (shift == 0) return *this;
            if (shift >= 128) return uint128_t(0, 0);
            if (shift >= 64) return uint128_t(_w0 << (shift - 64), 0);
            return uint128_t((_w1 << shift) | (_w0 >> (64 - shift)), _w0 << shift);
        }
        uint128_t shiftright(int shift) const
        {
            if (shift == 0) return *this;
            if (shift >= 128) return uint128_t(0, 0);
            if (shift >= 64) return uint128_t(0, _w1 >> (shift - 64));
            return uint128_t((_w1 >> shift), (_w1 << (64 - shift)) | _w0 >> shift);
        }
        friend std::ostream& operator<<(std::ostream& s, const uint128_t& rhs)
        {
            std::ios_base::fmtflags flags = s.flags();
            std::streamsize width = s.width();
            char fill = s.fill();

            std::string text;
            if (flags & std::ios_base::hex) {
                if (rhs == 0)
                {
                    text = "0";
                }
                else
                { 
                    auto copy(rhs);
                    do
                    {
                        int n = copy._w0 & 0xf;
                        char c = n < 10 ? '0' + n : ((flags & std::ios_base::uppercase) ? 'A' : 'a') + n - 10;
                        text = c + text;
                        copy >>= 4;
                    } while (copy != 0);
                }
            }
            else 
            {
                // assume decimal here
                if (rhs._w0 == 0 && rhs._w1 == 0)
                {
                    text = "0";
                }
                else
                {
                    uint64_t high = rhs._w1;
                    uint64_t low = rhs._w0;
                    while (high != 0 || low != 0) 
                    {
                        // Divide 128-bit number by 10
                        uint64_t remainder = high % 10;
                        high /= 10;

                        uint64_t temp = (remainder << 32) | (low >> 32);
                        uint64_t mid_quot = temp / 10;
                        uint64_t mid_rem = temp % 10;

                        temp = (mid_rem << 32) | (low & 0xFFFFFFFF);
                        uint64_t low_quot = temp / 10;
                        remainder = temp % 10;

                        low = (mid_quot << 32) | low_quot;

                        text = char('0' + remainder) + text;
                    }
                }
            }

            // Apply width
            if (width > static_cast<std::streamsize>(text.length())) {
                if (flags & std::ios_base::left) 
                {
                    text.append(width - text.length(), fill);
                }
                else 
                {
                    text.insert(0, width - text.length(), fill);
                }
            }

            s << text;
            s.width(0);

            return s;
        }
    };
}

#endif

