
#include "adder.h"

using namespace gui;

Adder::Adder(QGraphicsItem* parent)
	: UIElement(parent)
{
	setAspectRatio(1);
	setFixedHeight(2);

	configureSide(ConnectionSide::Top, { 0 });
	configureSide(ConnectionSide::Bottom, { 0 });
	configureSide(ConnectionSide::Left, { 0 });
	configureSide(ConnectionSide::Right, { 0 });

	addConnection(std::shared_ptr<UIConnection>(), "", ConnectionDirection::In, ConnectionSide::Left);
	addConnection(std::shared_ptr<UIConnection>(), "", ConnectionDirection::In, ConnectionSide::Right);
	addConnection(std::shared_ptr<UIConnection>(), "", ConnectionDirection::Out, ConnectionSide::Bottom);
}

void Adder::paintComponent(QPainter* painter)
{
	auto ib = innerBoundingBox();
	auto x = ib.left();
	auto y = ib.top();
	auto dx = ib.width();
	auto dy = ib.height();

	painter->setBrush(innerBrush());
	painter->setPen(outlinePen());

	painter->drawEllipse(x, y, dx, dy);
	QPen pen(outlinePen());
	pen.setWidthF(relativeWidth() * getScale() / 8.0);
	pen.setCapStyle(Qt::PenCapStyle::FlatCap);
	painter->setPen(pen);
	double scale = 0.2;
	painter->drawLine(QPointF(x + dx / 2, y + dy * scale), QPointF(x + dx / 2, y + dy * (1 - scale)));
	painter->drawLine(QPointF(x + dx * scale, y + dy / 2), QPointF(x + dx * (1 - scale), y + dy / 2));
}

double Adder::calculateInnerOffset(ConnectionSide side, double edgeOffset)
{
	auto r = relativeWidth() / 2;
	auto x = edgeOffset - r;
	auto angle = std::acos(x / r);
	auto offset = r * (1 - std::sin(angle));
	return -offset;
}
