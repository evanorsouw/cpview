
#include "and.h"

using namespace gui;

And::And(QGraphicsItem* parent)
	: UIElement(parent)
{
	setFixedHeight(2);

	configureSide(ConnectionSide::Top, { 0 });
	configureSide(ConnectionSide::Bottom, { 0 });

	addConnection(std::shared_ptr<UIConnection>(), ConnectionDirection::Out, ConnectionSide::Top);
	addConnection(std::shared_ptr<UIConnection>(), ConnectionDirection::In, ConnectionSide::Bottom);
	addConnection(std::shared_ptr<UIConnection>(), ConnectionDirection::In, ConnectionSide::Bottom);
}

void And::paintComponent(QPainter* painter)
{
	auto ib = innerBoundingBox();
	auto dx = ib.width();
	auto dy = ib.height();
	auto dc = std::min(dx, dy);
	auto x = ib.left();
	auto y = ib.top();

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
