
#include "mux.h"

using namespace gui;

Mux::Mux(QGraphicsItem* parent) : Mux(9, 3, parent)
{
}

Mux::Mux(double width, double height, QGraphicsItem* parent)
	: UIElement(parent)
{
	setFixedHeight(height);
	setMinimumWidth(width);

	_sideCoef = 0.3;
}

void Mux::paintComponent(QPainter *painter)
{
	auto x = getLeft() * getScale();
	auto y = getTop() * getScale();
	auto dx = getWidth() * getScale();
	auto dy = getHeight() * getScale();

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
		return -(_sideCoef * getHeight()) * (1.0-(edgeOffset / getHeight()));
	}
}
