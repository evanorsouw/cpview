
#include "adder.h"

using namespace gui;

Adder::Adder(double diameter, QGraphicsItem* parent)
	: UIElement(parent)
{
	setAspectRatio(1);
	setFixedHeight(diameter);
}

void Adder::paintComponent(QPainter* painter)
{
	auto x = getLeft() * getScale();
	auto y = getTop() * getScale();
	auto dx = getWidth() * getScale();
	auto dy = getHeight() * getScale();

	painter->setBrush(innerBrush());
	painter->setPen(outlinePen());

	painter->drawEllipse(x, y, dx, dy);
	QPen pen(outlinePen());
	pen.setWidthF(getWidth() / 4.0);
	pen.setCapStyle(Qt::PenCapStyle::FlatCap);
	painter->setPen(pen);
	double scale = 0.2;
	painter->drawLine(QPointF(x + dx / 2, y + dy * scale), QPointF(x + dx / 2, y + dy * (1 - scale)));
	painter->drawLine(QPointF(x + dx * scale, y + dy / 2), QPointF(x + dx * (1 - scale), y + dy / 2));
}

double Adder::calculateInnerOffset(ConnectionSide side, double edgeOffset)
{
	auto r = getWidth() / 2;
	auto x = edgeOffset - r;
	auto angle = std::acos(x / r);
	auto offset = r * (1 - std::sin(angle));
	return -offset;
}
