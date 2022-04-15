
#include "and.h"

using namespace gui;

And::And(QGraphicsItem* parent)
	: UIElement(parent)
{
	setFixedHeight(2);
	setMinimumWidth(2);

	configureSide(ConnectionSide::Top, { 0 });
	configureSide(ConnectionSide::Bottom, { 0 });
}

UIElement::UIPathElement And::elementPath(double scale)
{
	auto dx = getWidth() * scale;
	auto dy = getHeight() * scale;
	auto dc = std::min(dx, dy);
	auto x = getLeft() * scale;
	auto y = getTop() * scale;

	UIPathElement path(true);
	path.arcMoveTo(x, y, dx, dc, 0);
	path.arcTo(x, y, dx, dc, 0, 180);
	path.lineTo(x, y + dy);
	path.lineTo(x + dx, y + dy);
	path.lineTo(x + dx, y + dc/2);

	return path;
}
