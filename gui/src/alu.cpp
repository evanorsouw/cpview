
#include "alu.h"

using namespace gui;

Alu::Alu(QGraphicsItem *parent)
	: UIElement(parent)
{
	setFixedHeight(5);
	setMinimumWidth(10);
	_sideRc = 2;

	configureSide(ConnectionSide::Left, { 1,1,1 });
	configureSide(ConnectionSide::Right, { 1,1,1 });
	configureSide(ConnectionSide::Top, { 0 });
	configureSide(ConnectionSide::Bottom, { 2,1,2 });

	addConnection(std::shared_ptr<UIConnection>(), "A", ConnectionDirection::In, ConnectionSide::Bottom, 0);
	addConnection(std::shared_ptr<UIConnection>(), "B", ConnectionDirection::In, ConnectionSide::Bottom, 2);
	addConnection(std::shared_ptr<UIConnection>(), "Cin", ConnectionDirection::In, ConnectionSide::Left, 0);
	addConnection(std::shared_ptr<UIConnection>(), "Cout", ConnectionDirection::Out, ConnectionSide::Right, 0);
	addConnection(std::shared_ptr<UIConnection>(), "Func", ConnectionDirection::In, ConnectionSide::Right, 1);
	addConnection(std::shared_ptr<UIConnection>(), "C", ConnectionDirection::Out, ConnectionSide::Top);
}

void Alu::paintComponent(QPainter* painter)
{
	auto ib = innerBoundingBox();
	auto x = ib.left();
	auto y = ib.top();
	auto dx = ib.width();
	auto dy = ib.height();

	painter->setBrush(innerBrush());
	painter->setPen(outlinePen());

	QPainterPath path;
	path.moveTo(x, y + dy);
	path.lineTo(x + dy / _sideRc, y);
	path.lineTo(x + dx - dy / _sideRc, y);
	path.lineTo(x + dx, y + dy);
	path.lineTo(x + dx / 5 * 3, y + dy);
	path.lineTo(x + dx / 2, y + dy - _sideRc * (dx / 10));
	path.lineTo(x + dx / 5 * 2, y + dy);
	path.closeSubpath();
	painter->drawPath(path);
}

double Alu::calculateInnerOffset(ConnectionSide side, double edgeOffset)
{
	switch (side)
	{
	case ConnectionSide::Bottom:
	case  ConnectionSide::Top:
		return 0.0;
	case ConnectionSide::Left:
	case ConnectionSide::Right:
		return -(relativeHeight()/_sideRc) * (1.0 - (edgeOffset / relativeHeight()));
	}
}
