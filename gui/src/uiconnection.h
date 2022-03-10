
#ifndef _UICONNECTION_H
#define _UICONNECTION_H

#include <memory>
#include <string>
#include <vector>

#include "connectiontype.h"

class UIConnection
{
private:
	std::string _label;
	ConnectionType _type;

public:
	UIConnection(ConnectionType type, const std::string &label="")
		: _label(label)
		, _type(type)
	{ }

	const std::string& label() const { return _label; }
	const ConnectionType type() const { return _type; }
};

#endif
