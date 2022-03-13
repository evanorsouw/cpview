
#include "clockedlatch.h"

using namespace gui;

ClockedLatch::ClockedLatch(QGraphicsItem *parent)
	: UIElement(parent)
{
	setFixedHeight(4);
	setAspectRatio(2.5);

	configureSide(ConnectionSide::Top, { 0 });
	configureSide(ConnectionSide::Bottom, { 0 });
	configureSide(ConnectionSide::Left, { 0 });
	configureSide(ConnectionSide::Right, { 0 });

	addConnection(std::shared_ptr<UIConnection>(), ConnectionDirection::In, ConnectionSide::Left);
	addConnection(std::shared_ptr<UIConnection>(), ConnectionDirection::In, ConnectionSide::Bottom);
	addConnection(std::shared_ptr<UIConnection>(), ConnectionDirection::Out, ConnectionSide::Top);
}

void ClockedLatch::paintComponent(QPainter *painter)
{
	auto ib = innerBoundingBox();
	auto x = ib.left();
	auto y = ib.y() + ib.height() / 2 - getScale() / 2;
	auto dy = getScale();
	auto dx = getScale();

	painter->setBrush(innerBrush());

	painter->setPen(outlinePen());
	painter->drawRect(innerBoundingBox());

	QBrush clockBrush(QColor(100, 100, 255));
	painter->setBrush(clockBrush);
	QPointF points[3] = {
		QPointF(x, y),
		QPointF(x+dx,y+dy/2),
		QPointF(x, y+dy)
	};
	painter->drawPolygon(points, 3);
}

