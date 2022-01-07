
#ifndef _CPU_H_
#define _CPU_H_

#include "part.h"

namespace sim
{
	class cpu : public part
	{
	private:
		vector _address;
		vector _data;

	public:
		cpu(const cpu& rhs) = default;
		cpu(system sys);

		vector address() const { return _address; }
		cpu& setaddressdata(vector data) 
		{ 
			if (data.size() != 8)
				throw std::invalid_argument("cpu databus must be 8 bit");

			_data = data;
			return *this; 
		}

	};
}

#endif
