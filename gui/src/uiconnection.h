
#ifndef _UICONNECTION_H
#define _UICONNECTION_H

#include <memory>
#include <qstring.h>
#include <vector>

#include "connectiontype.h"

namespace gui {

class UIConnection
{
private:
	class _internal
	{
	private:
		static int _nextId;
	public:
		_internal() { id = _nextId++; }
		int id;
		QString label;
		ConnectionType type;
		std::vector<UIConnection> connectionsIn;
	};
	std::shared_ptr<_internal> _data;

private:
	UIConnection(ConnectionType type, const QString& label = "")
	{
		_data = std::make_shared<_internal>();
		_data->type = type;
		_data->label = label;
	}

public:
	UIConnection() {}
	UIConnection(const UIConnection& rhs) : _data(rhs._data) {}

	bool isValid() const { return _data.get() != nullptr; }

	static UIConnection create(ConnectionType vector, const QString& label)
	{
		return UIConnection(vector, label);
	}

	static UIConnection merge(std::initializer_list<UIConnection> connections, const QString& label)
	{
		auto connection = create(ConnectionType::Vector, label);
		connection._data->connectionsIn = connections;
		return connection;
	}

	UIConnection sub(const QString& label)
	{
		return merge({ *this }, label);
	}

	bool operator==(const UIConnection& rhs) const { return _data->id == rhs._data->id; }
	bool operator!=(const UIConnection& rhs) const { return !(*this == rhs); }

	const QString& label() const { return _data->label; }
	const ConnectionType type() const { return _data->type; }
};

}

#endif
