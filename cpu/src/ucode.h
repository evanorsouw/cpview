
#ifndef _USTEP_H_
#define _USTEP_H_

#include <initializer_list>
#include <stdexcept>
#include <string>
#include <vector>

#include "digitalsim.h"

namespace cpview
{
	class ucode
	{
	private:
		/* @brief definition of human readable fields and their values in each ucode line */
		struct ustepfield
		{
			const char* field;
			std::vector<const char*>values;
			int size;
			int offset;
		};

	private:
		inline static bool _staticinitialized;
		inline static std::vector<ustepfield> _ucodefields {
			/*  0 */ { "busrd", { "0","1" } },
			/*  1 */ { "buswr",{"0","1"} },
			/*  2 */ { "addr",{"pc","sp","x","y","t","fffe"}},
			/*  5 */ { "addrinc",{"0","1","2","-1","-2","bus"} },
			/*  8 */ { "addroff",{"0","1","2","-1","-2","a","b","ba","x","y"} },
			/* 12 */ { "srcxh",{"h","bus","alu"} },
			/* 14 */ { "srcxl",{"l","bus","alu"} },
			/* 16 */ { "srcah",{"h","bus","alu"} },
			/* 18 */ { "srcal",{"l","bus","alu"} },
			/* 20 */ { "carry",{"0","1","flg"} },
			/* 22 */ { "func",{"a","b","and","or","xor","not","adc","sbc","shl","shr"} },
			/* 26 */ { "aluoe",{"0","1"} },
			/* 27 */ { "alul",{"pch","pcl","sph","spl","xh","xl","yh","yl","a","b","flg"} },
			/* 31 */ { "alur",{"bus","0","1","-1"} },
			/* 33 */ { "srcf",{"bus","alu"} },
			/* 34 */ { "ujmp",{"0","1","2","3","4","5","6","7","8","9","10","11","12","13","14","15"} },
			/* 38 */ { "ucond",{"0","1","2","3","4","5","6","7","8","9","10","11","12","13","14","15"} },
			/* 42 */ { "load",{"0","1"} },
			/* 43 */ { "clrirq",{"0","1"} },
					 
			/* 44 */ { "clkpc",{"0","1"} },
			/* 45 */ { "clksp",{"0","1"} },
			/* 46 */ { "clkxh",{"0","1"} },
			/* 47 */ { "clkxl",{"0","1"} },
			/* 48 */ { "clkyh",{"0","1"} },
			/* 49 */ { "clkyl",{"0","1"} },
			/* 50 */ { "clkb",{"0","1"} },
			/* 51 */ { "clka",{"0","1"} },
			/* 52 */ { "clkth",{"0","1"} },
			/* 53 */ { "clktl",{"0","1"} },
			/* 54 */ { "clknz",{"0","1"} },
			/* 55 */ { "clkc",{"0","1"} },
			/* 56 */ { "clkv",{"0","1"} },
			/* 57 */ { "clki",{"0","1"} },
			/* 58 */ { "clke",{"0","1"} },
			/* 59 */ { "clkuaddr",{"0","1"} },
			/* 60 */ { "clkclrirq",{"0","1"} }
		};
		std::vector<uint64_t> _ucode;

	public:
		ucode() 
		{ 
			initializeStatics();  
			next(); 
		}

		/* @return the number of steps in this instance */
		size_t size() const { return _ucode.size(); }

		/* @get the ucode bits at the given position */
		uint64_t operator[](size_t idx) const { return _ucode[idx]; }

		// builder methods
		ucode& busrd() { return addMaskToStep(getmask("busrd", "1")); }
		ucode& buswr() { return addMaskToStep(getmask("buswr", "1")); }
		ucode& addr(const char* sel) { return addMaskToStep(getmask("addr", sel)); }
		ucode& addrinc(int value) { return addrinc(std::to_string(value).c_str()); }
		ucode& addrinc(const char* sel) { return addMaskToStep(getmask("addrinc", sel)); }
		ucode& addroff(int value) { return addroff(std::to_string(value).c_str()); }
		ucode& addroff(const char* sel) { return addMaskToStep(getmask("addroff", sel)); }
		ucode& srcxh(const char *sel) { return addMaskToStep(getmask("srcxh", sel)); }
		ucode& srcxl(const char *sel) { return addMaskToStep(getmask("srcxl", sel)); }
		ucode& srcah(const char *sel) { return addMaskToStep(getmask("srcah", sel)); }
		ucode& srcal(const char *sel) { return addMaskToStep(getmask("srcal", sel)); }
		ucode& carry(int value) { return carry(std::to_string(value).c_str()); }
		ucode& carry(const char* sel) { return addMaskToStep(getmask("carry", sel)); }
		ucode& func(const char* sel) { return addMaskToStep(getmask("func", sel)); }
		ucode& aluoe() { return addMaskToStep(getmask("aluoe", "1")); }
		ucode& alul(const char* sel) { return addMaskToStep(getmask("alul", sel)); }
		ucode& alur(int value) { return alur(std::to_string(value).c_str()); }
		ucode& alur(const char* sel) { return addMaskToStep(getmask("alur", sel)); }
		ucode& srcf(int value) { return srcf(std::to_string(value).c_str()); }
		ucode& srcf(const char* sel) { return addMaskToStep(getmask("srcf", sel)); }
		ucode& ujmp(int offset) { return addMaskToStep(getmask("ujmp", std::to_string(offset).c_str())); }
		ucode& load() { return addMaskToStep(getmask("load", "1")); }
		ucode& clrirq() { return addMaskToStep(getmask("clrirq", "1")); }

		/* @brief enable 1 up to 5 clocks in this step
		 * @param c1 name of clock to enable
		 */
		ucode& clock(const char* c1) { return clock({ c1 }); }

		/* @brief enable 1 up to 5 clocks in this step
		 * @param c1 name of clock to enable
		 * @param c2 name of clock to enable
		 */
		ucode& clock(const char* c1, const char* c2) { return clock({ c1, c2 }); }

		/* @brief enable 1 up to 5 clocks in this step
		 * @param c1 name of clock to enable
		 * @param c2 name of clock to enable
		 * @param c3 name of clock to enable
		 */
		ucode& clock(const char* c1, const char* c2, const char* c3) { return clock({ c1, c2, c3 }); }

		/* @brief enable 1 up to 5 clocks in this step
		 * @param c1 name of clock to enable
		 * @param c2 name of clock to enable
		 * @param c3 name of clock to enable
		 * @param c4 name of clock to enable
		 */
		ucode& clock(const char* c1, const char* c2, const char* c3, const char* c4) { return clock({ c1, c2, c3, c4 }); }

		/* @brief enable 1 up to 5 clocks in this step 
		 * @param c1 name of clock to enable
		 * @param c2 name of clock to enable
		 * @param c3 name of clock to enable
		 * @param c4 name of clock to enable
		 * @param c5 name of clock to enable
		 */
		ucode& clock(const char* c1, const char* c2, const char* c3, const char* c4, const char* c5) { return clock({ c1, c2, c3, c4, c5 }); }

		/* @brief enable an arbitrary number of clocks with a initializer list 
		 * @param clocks a list of clock names to enable
		 */
		ucode& clock(const std::initializer_list<const char*> &clocks)
		{
			for (const char* clk : clocks)
			{
				addMaskToStep(getmask((std::string("clk") + clk).c_str(), "1"));
			}
			return *this;
		}

		/* @brief complete ustep and move to next step */
		ucode& next()
		{
			_ucode.push_back(0ull);
			return *this;
		}

		static const ustepfield &getFieldDefinition(const char* field)
		{
			initializeStatics();
			auto it = std::find_if(_ucodefields.begin(), _ucodefields.end(), [&](const ustepfield& ucf) {
				return !strcmp(ucf.field, field);
			});
			if (it == _ucodefields.end())
				throw new std::runtime_error("invalid ucode-field");
			return *it;
		}

		static uint32_t ucodesize()
		{
			initializeStatics();
			auto &last = _ucodefields[_ucodefields.size() - 1];
			return last.offset + last.size;
		}

	private:
		static void initializeStatics()
		{
			if (_staticinitialized)
				return;
			_staticinitialized = true;
			int offset = 0;
			for (auto &step : _ucodefields)
			{
				auto nvalues = step.values.size();
				step.size = static_cast<int>(std::ceil(std::log(nvalues) / std::log(2)));
				step.offset = offset;
				offset += step.size;
			}
		}
		uint64_t getmask(const char* field, const char* value) const
		{
			auto itfield = std::find_if(_ucodefields.begin(), _ucodefields.end(), [&](ustepfield ip) {return !_strcmpi(ip.field, field); });
			if (itfield == _ucodefields.end())
				throw std::runtime_error((std::string("step field='") + field + "' is unknown").c_str());

			for (auto i = 0; i < itfield->values.size(); ++i)
			{
				if (!_strcmpi(itfield->values[i], value))
				{
					auto bits = (i & ~(~0ll << itfield->size)) << itfield->offset;
					return bits;
				}
			}
			throw std::runtime_error((std::string("value='") + value + "' is unknown for field='" + field + "'").c_str());
		}
		ucode& addMaskToStep(uint64_t mask)
		{
			auto i = _ucode.size() - 1;
			_ucode[i] = _ucode[i] | mask;
			return *this;
		}
	};
}

#endif
