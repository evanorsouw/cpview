
#ifndef _UICONNECTION_H
#define _UICONNECTION_H

#include <memory>
#include <qstring.h>
#include <vector>

#include "connectiontype.h"
#include "uielementdraw.h"

namespace gui {

class UIConnection : public UIElementDraw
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
	UIConnection(ConnectionType type, const QString& label = "");

public:
	UIConnection();
	UIConnection(const UIConnection& rhs);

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

	void setRoute(std::initializer_list<int> lengths);

	bool operator==(const UIConnection& rhs) const { return _data->id == rhs._data->id; }
	bool operator!=(const UIConnection& rhs) const { return !(*this == rhs); }

	const QString& label() const { return _data->label; }
	const ConnectionType type() const { return _data->type; }

protected:
	UIPathElement elementPath(double scale) override;
};

}

#endif
