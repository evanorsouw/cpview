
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

void And::paintComponent(QPainter* painter)
{
	auto dx = getWidth() * getScale();
	auto dy = getHeight() * getScale();
	auto dc = std::min(dx, dy);
	auto x = getLeft() * getScale();
	auto y = getTop() * getScale();

	painter->setBrush(innerBrush());
	painter->setPen(outlinePen());

	QPainterPath path;
	path.arcMoveTo(x, y, dx, dc, 0);
	path.arcTo(x, y, dx, dc, 0, 180);
	path.lineTo(x, y + dy);
	path.lineTo(x + dx, y + dy);
	path.lineTo(x + dx, y + dc/2);
	painter->drawPath(path);
}
