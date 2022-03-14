
#include "clockedlatch.h"

using namespace gui;

ClockedLatch::ClockedLatch(QGraphicsItem *parent)
	: UIElement(parent)
{
	setFixedHeight(3);
	setMinimumWidth(8);

	configureSide(ConnectionSide::Top, { 0 });
	configureSide(ConnectionSide::Bottom, { 0 });
	configureSide(ConnectionSide::Left, { 0 });
	configureSide(ConnectionSide::Right, { 0 });

	addConnection(std::shared_ptr<UIConnection>(), "", ConnectionDirection::In, ConnectionSide::Left);
	addConnection(std::shared_ptr<UIConnection>(), "In", ConnectionDirection::In, ConnectionSide::Bottom);
	addConnection(std::shared_ptr<UIConnection>(), "Out", ConnectionDirection::Out, ConnectionSide::Top);
}

void ClockedLatch::paintComponent(QPainter *painter)
{
	auto ib = innerBoundingBox();
	auto x = ib.left();
	auto y = ib.y() + ib.height() / 2;
	auto dy = getScale() * 0.8;
	auto dx = getScale() * 0.8;

	painter->setBrush(innerBrush());

	painter->setPen(outlinePen());
	painter->drawRect(innerBoundingBox());

	QBrush clockBrush(QColor(100, 100, 255));
	painter->setBrush(clockBrush);
	QPointF points[3] = {
		QPointF(x, y - dy / 2),
		QPointF(x + dx,y),
		QPointF(x, y + dy / 2)
	};
	painter->drawPolygon(points, 3);
}

