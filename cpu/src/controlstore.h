
#ifndef _CONTROLSTORE_H_
#define _CONTROLSTORE_H_

#include <iostream>
#include <map>
#include <set>
#include <string>

#include "part.h"
#include "tokenizer.h"
#include "vector.h"

namespace cpview
{
	class controlstore : public sim::part
	{
	private:
		struct microstepfield
		{
			const char* field;
			std::vector<const char*>values;
			int size;
			int offset;
		};

	private:
		sim::vector _address;
		sim::vector _decoded;
		std::vector<std::string> _errors;
		sim::memory _ctrlstore;
		static bool _staticinit;
		static std::vector<microstepfield> _microcodefields;
		static std::vector<microstepfield> _instructionfields;

	public:
		controlstore(const controlstore& rhs) = default;
		controlstore(const sim::vector& romvector);

		std::vector<std::string> load(std::string microcodefile);
		std::vector<std::string> compile(std::string controlstore, std::string source);

		sim::vector address() const { return _address; }
		sim::vector decoded() const { return _decoded; }

		sim::vector seladdr() const { return getDecodedVector("seladdr"); }
		sim::vector seladdrinc() const { return getDecodedVector("seladdrinc"); }
		sim::vector seladdroff() const { return getDecodedVector("seladdroff"); }
		sim::vector selalua() const { return getDecodedVector("selalua"); }
		sim::vector selalub() const { return getDecodedVector("selalub"); }
		sim::wire selflags() const { return getDecodedWire("selflags"); }
		sim::vector selcarry() const { return getDecodedVector("selcarry"); }
		sim::vector func() const { return getDecodedVector("func"); }
		sim::wire aluoe() const { return getDecodedWire("aluoe"); }
		sim::wire enclkpc()   const { return getDecodedWire("clkpc"); }
		sim::wire enclksp()   const { return getDecodedWire("clksp"); }
		sim::wire enclktmpl() const { return getDecodedWire("clktmpl"); }
		sim::wire enclktmph() const { return getDecodedWire("clktmph"); }
		sim::wire enclkx()    const { return getDecodedWire("clkx"); }
		sim::wire enclkacc()  const { return getDecodedWire("clkacc"); }
		sim::wire enclknz()   const { return getDecodedWire("clknz"); }
		sim::wire enclkc()    const { return getDecodedWire("clkc"); }
		sim::wire enclkins()  const { return getDecodedWire("clkins"); }
		sim::wire busrd()     const { return getDecodedWire("busrd"); }
		sim::wire buswr()     const { return getDecodedWire("buswr"); }
		sim::vector step()    const { return getDecodedVector("step"); }

	private:
		void initializeStatics();
		void initializeMicrostep(std::vector<microstepfield>& steps);
		void alignParser(tokenizer& tok);
		bool compileInstruction(tokenizer& tok);
		bool parseKeyValueSet(tokenizer& tok, std::map<std::string, int>& values, const std::vector<microstepfield>& keys);
		bool processInstructionStep(const std::map<std::string, int>& instructionSet, const std::map<std::string, int>& stepSet);
		bool addError(const std::string& error);
		bool parseFieldName(tokenizer& tok, std::string& name);
		bool parseFieldValue(tokenizer& tok, std::string& value);
		bool hextoint(std::string s, int& v);
		bool hextoint(char c, int& v);
		sim::vector getDecodedVector(const char* key) const;
		sim::wire getDecodedWire(const char* key) const;
	};
}

#endif
