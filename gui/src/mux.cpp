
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


UIElement::UIPathElement Mux::elementPath(double scale) 
{
	auto x = getLeft() * scale;
	auto y = getTop() * scale;
	auto dx = getWidth() * scale;
	auto dy = getHeight() * scale;

	UIPathElement path(true);
	path.moveTo(QPointF(x, y + dy));
	path.lineTo(x + dy * _sideCoef, y);
	path.lineTo(x + dx - dy * _sideCoef, y);
	path.lineTo(x + dx, y + dy);
	path.closeSubpath();

	return { path };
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
