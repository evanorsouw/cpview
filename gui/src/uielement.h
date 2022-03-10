
#ifndef _UIELEMENT_H
#define _UIELEMENT_H

#include <memory>
#include <string>
#include <vector>

#include "uiconnection.h"
#include "widget.h"

namespace gui
{

enum class ConnectionSide { Top, Left, Right, Bottom };
enum class ConnectionDirection { In, Out };

// 1.0 = distance between 2 inputs.
class UIElement : public Widget
{
private:
	struct connectionpos
	{
		std::shared_ptr<UIConnection> connection;
		ConnectionDirection direction;
		ConnectionSide side;
		double offset;
	};
	std::vector<connectionpos> _connections;

public:
	UIElement(QGraphicsItem* parent);
	UIElement& addConnection(std::shared_ptr<UIConnection> connection, ConnectionDirection direction, ConnectionSide side, double offset = 0.5);

	virtual int connectionWidth() const;
	virtual int connectionHeight() const;

	// QGraphicsItems overrides
	void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget);
};

}

#endif
