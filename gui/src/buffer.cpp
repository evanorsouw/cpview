
#include <qpainterpath.h>

#include "buffer.h"

using namespace gui;

Buffer::Buffer(QGraphicsItem* parent)
	: UIElement(parent)
{
	setFixedHeight(1.2);
	setMinimumWidth(1.2);

	configureSide(ConnectionSide::Top, { 0 });
	configureSide(ConnectionSide::Bottom, { 0 });
}

UIElement::UIPathElement Buffer::elementPath(double scale)
{
	auto ib = innerBoundingBox();
	auto dx = ib.width();
	auto dy = ib.height();
	auto x = ib.left();
	auto y = ib.top();

	UIPathElement path(true);
	path.moveTo(x, y+dy);
	path.lineTo(x+dx/2, y);
	path.lineTo(x + dx, y + dy);
	path.closeSubpath();

	return path;
}
