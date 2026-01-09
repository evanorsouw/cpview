
#ifndef _UCODE_PARSER_H_
#define _UCODE_PARSER_H_

#include <vector>
#include <memory>

#include <rapidjson/reader.h>
#include <rapidjson/cursorstreamwrapper.h>
#include <rapidjson/filereadstream.h>

#include "uint128.h"

namespace cpview
{
    struct instruction
    {
        std::string mnemonic;
        uint8_t opcode = 0;
        std::string operand1;
        std::string operand2;
        std::vector<sim::uint128_t> ucode;
    };

    struct fixeducode
    {
        uint64_t offset = 0;
        std::vector<sim::uint128_t> ucode;
    };

    /* @brief this class parses a ucode-json file.
     * This class processes the file and writes the result in 2 internal vectors.
     * First is the fixed ucode at predefined ucode addresses (reset/interupt handlers).
     * Secondly the information pertaining all opcodes and their ucode.
     * The instruction info includes everything to parse/genmerate the assembly using
     * these same opcodes.
     * 
     * A very trivial way to parse this would be to read the entire json as 'a 'document'.
     * this would allow to extract everything in a few loops. The drawback is that when 
     * a semantic is detected we have no idea where in the original source this was.
     * Effectively we cannot provide proper feedback.
     * This is why the rather elaborate sax-parsing construction is used. The rapidjson
     * library provides means to retrieve the position in the stream while processing.
     */
    class UCodeParser
    {
        friend rapidjson::Reader;

    private:
        std::shared_ptr<rapidjson::CursorStreamWrapper<rapidjson::StringStream>> _csw;
        std::string _pendingkey;
        std::string _errormsg;
        std::string _path;
        std::vector<fixeducode> _fixedUcode;
        std::vector<instruction> _instructions;

    public:    
        /* @brief parse the contents of a ucode file.
         * @param ucode the json content of the ucode file 
         * @returns true if successful
         */
        bool parse(const std::string& ucode);

        /* @returns the error message in case parsing failed. */
        const std::string& errormsg() const { return _errormsg; }

        /* @return the full list of fixed ucode in case parsing was successful. */
        const std::vector<fixeducode> fixeducodes() const { return _fixedUcode; }

        /* @return the full list of instructions in case parsing was successful. */
        const std::vector<instruction> instructions() const { return _instructions; }

    protected:
        bool Key(const char* str, rapidjson::SizeType length, bool copy);
        bool Null() { return error("floating point values not allowed here"); }
        bool Bool(bool b) { return error("floating point values not allowed here"); }
        bool RawNumber(const rapidjson::UTF8<>::Ch* str, rapidjson::SizeType length, bool copy);
        bool Int(int i) { return integer(i); }
        bool Uint(unsigned u) { return integer(u); }
        bool Int64(int64_t i) { return integer(i); }
        bool Uint64(uint64_t u) { return integer(u); }
        bool Double(double d) { return error("floating point values not allowed here"); }
        bool String(const char* str, rapidjson::SizeType length, bool copy);
        bool StartObject();
        bool EndObject(rapidjson::SizeType memberCount);
        bool StartArray();
        bool EndArray(rapidjson::SizeType elementCount);

    private:
        bool integer(int64_t value);
        bool error(std::string msg);
        bool constructUCode(const std::string& config, sim::uint128_t& line);
        void extendPath();
        void shrinkPath();
        template<typename T> bool value2Number(const std::string s, T& number)
        {
            std::size_t pos;
            try
            {
                auto value = (const std::string&)s;
                number = (T)std::stoll(value, &pos, 0);
                return pos == value.size();
            }
            catch (std::invalid_argument) { return false; }
            return false;
        }
    };

}

#endif

