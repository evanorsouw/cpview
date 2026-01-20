
#ifndef _STRINGTOOL_H_
#define _STRINGTOOL_H_

namespace shared
{

    inline bool iequals(const std::string& a, const std::string& b)
    {
        return a.size() == b.size() &&
            std::equal(a.begin(), a.end(), b.begin(),
                [](char a, char b) {
                    return std::tolower(static_cast<unsigned char>(a)) ==
                        std::tolower(static_cast<unsigned char>(b));
                });
    }

    inline std::string tolower(const std::string& s)
    {
        auto copy = s;
        std::for_each(copy.begin(), copy.end(), [](char& c) { c = std::tolower(c); });
        return copy;
    }

    inline std::string toupper(const std::string& s)
    {
        auto copy = s;
        std::for_each(copy.begin(), copy.end(), [](char& c) { c = std::toupper(c); });
        return copy;
    }

}

#endif