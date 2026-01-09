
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

            std::ostringstream temp;
            temp.flags(flags);

            if (flags & std::ios_base::hex) {
                if (rhs._w1 != 0) {
                    temp << std::hex << rhs._w1
                        << std::setfill('0') << std::setw(16) << rhs._w0;
                }
                else {
                    temp << std::hex << rhs._w0;
                }
            }
            else {
                // Fallback to hex for simplicity
                if (rhs._w1 != 0) {
                    temp << "0x" << std::hex << rhs._w1
                        << std::setfill('0') << std::setw(16) << rhs._w0;
                }
                else {
                    temp << "0x" << std::hex << rhs._w0;
                }
            }

            std::string result = temp.str();

            // Apply width
            if (width > static_cast<std::streamsize>(result.length())) {
                if (flags & std::ios_base::left) {
                    result.append(width - result.length(), fill);
                }
                else {
                    result.insert(0, width - result.length(), fill);
                }
            }

            s << result;
            s.width(0);

            return s;
        }
    };
}

#endif

