
#include "mux.h"

using namespace gui;

Mux::Mux(QGraphicsItem* parent) : Mux(9, 3, parent)
{
}

Mux::Mux(const std::string name, double width, double height, QGraphicsItem* parent)
	: UIElement(parent)
{
	setName(name);
	setFixedHeight(height);
	setMinimumWidth(width);

	_sideCoef = 0.3;
}


std::vector<QPointF> Mux::elementPolygon()
{
	auto x = getLeft();
	auto y = getTop();
	auto dx = getWidth();
	auto dy = getHeight();

	return {
		QPointF(x, y + dy),
		QPointF(x + dy * _sideCoef,y),
		QPointF(x + dx - dy * _sideCoef,y),
		QPointF(x + dx, y + dy)
	};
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
