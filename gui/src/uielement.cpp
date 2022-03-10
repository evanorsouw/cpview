
#include <algorithm>

#include "uielement.h"

using namespace gui;

UIElement::UIElement(QGraphicsItem* parent)
	: Widget(parent)
{
	setBoundingRect(10, 10, 80, 30);
}

UIElement& UIElement::addConnection(std::shared_ptr<UIConnection> connection, ConnectionDirection direction, ConnectionSide side, double offset)
{
	offset = std::max(std::min(1.0, offset), 0.0);

	connectionpos p;
	p.connection = connection;
	p.direction = direction;
	p.side = side;
	p.offset = offset;
	_connections.push_back(p);

	return *this;
}

int UIElement::connectionWidth() const
{
	auto top = std::count_if(_connections.begin(), _connections.end(), [&](const connectionpos& p) {return p.side == ConnectionSide::Top; });
	auto bottom = std::count_if(_connections.begin(), _connections.end(), [&](const connectionpos& p) {return p.side == ConnectionSide::Bottom; });
	return static_cast<int>(std::max(top, bottom));
}

int UIElement::connectionHeight() const
{
	auto left = std::count_if(_connections.begin(), _connections.end(), [&](const connectionpos& p) {return p.side == ConnectionSide::Left; });
	auto right = std::count_if(_connections.begin(), _connections.end(), [&](const connectionpos& p) {return p.side == ConnectionSide::Right; });
	return static_cast<int>(std::max(left, right));
}

void UIElement::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
	painter->setRenderHint(QPainter::Antialiasing);
	painter->drawRoundedRect(boundingRect(), 3, 3);;
}

