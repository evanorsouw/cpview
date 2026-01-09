
#ifndef _MUX_H_
#define _MUX_H_

#include <iostream>
#include <string>

#include "component.h"

namespace sim
{
	class system;

	class mux : public component
	{
	public:
		struct muxdata : public componentdata {
			uint32_t nselector = 0;
		};
	public:
		mux(const mux& rhs) = default;

		/* @brief Construct a multiplexer instance with a specified number of 
		 * input and outputs.
		 * @param sys the clock system to use
		 * @param n number of input bits
		 * @param nselector number of selector bits
		 */
		mux(const system& sys, uint32_t n, uint32_t nselector) : mux(sys, "", n, nselector) {}

		/* @brief Construct a multiplexer instance with a specified number of 
		 * input and outputs and a name.
		 * @param sys the clock system to use
		 * @param name the symbolic name for this instance for reporting purposes
		 * @param n number of input bits
		 * @param nselector number of selector bits
		 */
		mux(const system& sys, const std::string& name, uint32_t n, uint32_t nselector);

		/* @brief Construct a multiplexer instance with a selector and a specified width.
		 * @param selector the selector vector to use.
		 * @param n te width of the multiplexer
		 */
		mux(const vector& selector, uint32_t n) : mux("", selector, n) {}

		/* @brief Construct a named multiplexer instance with a selector and a specified width.
		 * @param name the symbolic name for this instance for reporting purposes
		 * @param selector the selector vector to use.
		 * @param n te width of the multiplexer
		 */
		mux(const std::string& name, const vector& selector, uint32_t n);

		mux(const wire& selector, const vector& input0, const vector& input1) : mux("", selector, { input0, input1 }) {}
		mux(const std::string& name, const wire& selector, const vector& input0, const vector& input1) : mux(name, selector, { input0, input1 }) {}
		mux(const vector& selector, const vector& input0, const vector& input1) : mux("", selector, { input0, input1 }) {}
		mux(const std::string& name, const vector& selector, const vector& input0, const vector& input1) : mux(name, selector, { input0, input1 }) {}
		mux(const vector& selector, const vector& input0, const vector& input1, const vector& input2) : mux("", selector, { input0, input1, input2 }) {}
		mux(const std::string& name, const vector& selector, const vector& input0, const vector& input1, const vector& input2) : mux(name, selector, { input0, input1, input2 }) {}
		mux(const vector& selector, const vector& input0, const vector& input1, const vector& input2, const vector& input3) : mux("", selector, { input0, input1, input2,input3 }) {}
		mux(const std::string& name, const vector& selector, const vector& input0, const vector& input1, const vector& input2, const vector& input3) : mux(name, selector, { input0, input1, input2,input3 }) {}
		mux(const wire& selector, std::initializer_list<vector>& inputs) : mux("", vector(selector), inputs) {}
		mux(const std::string& name, const wire& selector, std::initializer_list<vector>& inputs) : mux(name, vector(selector), inputs) {}
		mux(const vector& selector, const std::initializer_list<vector>& inputs) : mux("", selector, inputs) {}
		mux(const std::string& name, const vector& selector, const std::initializer_list<vector>& inputs);

		/* @brief Connect all input vectors to the multiplexer.
		 * if inputs contains too many vector an exception is raised, if there
		 * are too few, the remainder is undefined.
		 * @param inputs the input vectors to connect to this mux.
		 * @return this
		 */
		mux& setin(std::initializer_list<vector> inputs);

		/* @brief Connect an input vector to 1 multiplexer input
		 * @param idx the multiplexer input to assign
		 * @param inputs the input vector to connect to this input.
		 * @return this
		 */
		mux& setin(uint32_t idx, const vector& inputs);

		/* @brief Retrieve the vector connected to a multiplexer input.
		 * @param idx the multiplexer input to retrieve
		 * @return the connected input vector.
		 */
		vector getin(uint32_t idx) const;
		
		/* @brief Set the selector vector to us
		 * @param selector the vector used for input selection
		 * @return this
		 */
		mux& setsel(const vector& selector);
		
		/* @brief Set the selector vector to us
		 * @param selector the vector used for input selection
		 * @return this
		 */
		vector getsel() const { return getinputvector(0, getcompdata<muxdata>()->nselector); }

		/* @return The output vector of this multiplexer. */
		vector q() const { return getoutputvector(0, getnoutputs()); }

		/* @return the output of this latch appended with another vector */
		vector append(const vector& rhs) { return q().append(rhs); }

		operator vector() const { return q(); }

	private:
		std::function<void(systemstate*, const componentstate*)> process();
		uint32_t getMuxWidth(const std::initializer_list<vector>& inputs);
	};
}

inline std::ostream& operator <<(std::ostream& s, const sim::mux & rhs)
{
	auto q = rhs.q();
	for (auto i = rhs.getnoutputs(); i-->0; )
	{
		s << q[i];
	}
	return s;
}

#endif
