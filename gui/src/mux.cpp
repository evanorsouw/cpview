
#include "mux.h"

using namespace gui;

Mux::Mux(QGraphicsItem *parent)
	: UIElement(parent)
{
	setFixedHeight(4);
	setMinimumWidth(9);
	_sideCoef = 0.3;

	configureSide(ConnectionSide::Left, { 0 });
	configureSide(ConnectionSide::Top, { 0 });
	configureSide(ConnectionSide::Bottom, { 0,0 });

	addConnection(std::shared_ptr<UIConnection>(), "sel", ConnectionDirection::In, ConnectionSide::Left);
	addConnection(std::shared_ptr<UIConnection>(), "i0", ConnectionDirection::In, ConnectionSide::Bottom, 0);
	addConnection(std::shared_ptr<UIConnection>(), "i1", ConnectionDirection::In, ConnectionSide::Bottom, 1);
	addConnection(std::shared_ptr<UIConnection>(), "Out", ConnectionDirection::In, ConnectionSide::Top);
}

void Mux::paintComponent(QPainter *painter)
{
	auto ib = innerBoundingBox();
	auto x = ib.left();
	auto y = ib.top();
	auto dx = ib.width();
	auto dy = ib.height();

	painter->setBrush(innerBrush());
	painter->setPen(outlinePen());

	QPointF points[] = {
		QPointF(x, y + dy),
		QPointF(x + dy * _sideCoef,y),
		QPointF(x + dx - dy * _sideCoef,y),
		QPointF(x + dx, y + dy)
	};
	painter->drawPolygon(points, 4);
}

double Mux::calculateInnerOffset(ConnectionSide side, double edgeOffset)
{
	switch (side)
	{
	case ConnectionSide::Bottom:
	case  ConnectionSide::Top:
		return 0.0;
	default:
		return -(_sideCoef * relativeHeight()) * (1.0-(edgeOffset / relativeHeight()));
	}
}
