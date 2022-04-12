
#include "alu.h"

using namespace gui;

Alu::Alu(const std::string name, double width, double height, QGraphicsItem *parent)
	: UIElement(parent)
{
	setName(name);
	setFixedHeight(height);
	setMinimumWidth(width);
	_sideRc = 2;

	configureSide(ConnectionSide::Left, { 1,1,1 });
	configureSide(ConnectionSide::Right, { 1,1,1 });
	configureSide(ConnectionSide::Bottom, { 2,1,2 });
}

void Alu::paintComponent(QPainter* painter)
{
	auto x = getLeft() * getScale();
	auto y = getTop() * getScale();
	auto dx = getWidth() * getScale();
	auto dy = getHeight() * getScale();

	painter->setBrush(innerBrush());
	painter->setPen(outlinePen());

	QPainterPath path;
	int n = 4;
	path.moveTo(x, y + dy);
	path.lineTo(x + dy / _sideRc, y);
	path.lineTo(x + dx - dy / _sideRc, y);
	path.lineTo(x + dx, y + dy);
	path.lineTo(x + dx / (n * 2 + 1) * (n + 1), y + dy);
	path.lineTo(x + dx / 2, y + dy - _sideRc * (dx / ((n * 2 + 1) * 2)));
	path.lineTo(x + dx / (n * 2 + 1) * n, y + dy);
	path.closeSubpath();
	painter->drawPath(path);
}

double Alu::calculateInnerOffset(ConnectionSide side, double edgeOffset)
{
	switch (side)
	{
	case ConnectionSide::Left:
	case ConnectionSide::Right:
		return -(getHeight()/_sideRc) * (1.0 - (edgeOffset / getHeight()));
	}
	return 0.0;
}
