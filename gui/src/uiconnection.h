
#ifndef _UICONNECTION_H
#define _UICONNECTION_H

#include <memory>
#include <qstring.h>
#include <vector>

#include "connectiontype.h"

class UIConnection
{
private:
	QString _label;
	ConnectionType _type;

public:
	UIConnection(ConnectionType type, const QString &label="")
		: _label(label)
		, _type(type)
	{ }

	const QString& label() const { return _label; }
	const ConnectionType type() const { return _type; }
};

#endif
