
#include "adder.h"

using namespace gui;

Adder::Adder(double diameter, QGraphicsItem* parent)
	: UIElement(parent)
{
	setAspectRatio(1);
	setFixedHeight(diameter);
}

UIElement::UIPathElement Adder::elementPath(double scale)
{
	auto x = getLeft() * scale;
	auto y = getTop() * scale;
	auto dx = getWidth() * scale;
	auto dy = getHeight() * scale;

	UIPathElement path(true);
	path.addEllipse(x, y, dx, dy);

	double offset = 0.2;
	path.moveTo(QPointF(x + dx / 2, y + dy * offset));
	path.lineTo(QPointF(x + dx / 2, y + dy * (1 - offset)));
	path.moveTo(QPointF(x + dx * offset, y + dy / 2));
	path.lineTo(QPointF(x + dx * (1 - offset), y + dy / 2));

	return { path };
}

double Adder::calculateInnerOffset(ConnectionSide side, double edgeOffset)
{
	auto r = getWidth() / 2;
	auto x = edgeOffset - r;
	auto angle = std::acos(x / r);
	auto offset = r * (1 - std::sin(angle));
	return -offset;
}
