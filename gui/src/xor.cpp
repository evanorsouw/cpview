
#include "xor.h"

using namespace gui;

Xor::Xor(QGraphicsItem* parent, bool isXor)
	: UIElement(parent)
	, _isXor(isXor)
{
	setFixedHeight(2 * (isXor ? _curveDistanceFactor : 1));
	setMinimumWidth(2);

	configureSide(ConnectionSide::Top, { 0 });
	configureSide(ConnectionSide::Bottom, { 0 });
}

void Xor::paintComponent(QPainter* painter)
{
	auto dx = getWidth() * getScale();
	auto dy2 = getHeight() * getScale() / (_isXor ? _curveDistanceFactor : 1);
	auto dy = dy2 * 0.7;
	auto x = getLeft() * getScale();
	auto y = getTop() * getScale();

	painter->setBrush(innerBrush());
	painter->setPen(outlinePen());

	// the sides of the or-gate consist of 45 degrees arcs.
	auto cs = cos(M_PI / 4);
	auto diameterx = dx / (1 - cs);
	auto diametery = 2 * dy / cs;
	auto rdy = diametery * (1.0 - cs) / 2;

	QPainterPath path;
	path.arcMoveTo(x, y - rdy, diameterx, diametery, 180);
	path.arcTo(x, y - rdy, diameterx, diametery, 180, -45);
	path.arcTo(x + dx - diameterx, y - rdy, diameterx, diametery, 45, -45);

	// for bottom line, we use an arc from a circle with diameter of x.
	auto ab = std::acos(dx / diameterx);
	auto rdy2 = (1 - std::sin(ab)) * diameterx / 2;
	auto startAngle = qRadiansToDegrees(ab);
	auto arcLength = (90 - startAngle) * 2;
	path.arcTo(x + dx / 2 - diameterx / 2, y + dy2 - rdy2, diameterx, diameterx, startAngle, arcLength);
	path.closeSubpath();
	painter->drawPath(path);

	if (_isXor)
	{
		QPainterPath path2;
		path2.arcMoveTo(x + dx / 2 - diameterx / 2, y + dy2 * _curveDistanceFactor - rdy2, diameterx, diameterx, startAngle);
		path2.arcTo(x + dx / 2 - diameterx / 2, y + dy2 * _curveDistanceFactor - rdy2, diameterx, diameterx, startAngle, arcLength);
		painter->setBrush(QBrush(QColor(Qt::GlobalColor::transparent)));
		painter->drawPath(path2);
	}
}

double Xor::calculateInnerOffset(ConnectionSide side, double edgeOffset)
{
	if (side != ConnectionSide::Bottom)
		return 0.0;

	auto dx = getWidth();
	edgeOffset -= dx / 2;

	// calculate diameter same way as it is done in paintComponent()
	auto cs = cos(M_PI / 4);
	auto diameter = dx / (1 - cs);
	auto radius = diameter / 2;

	auto abFixed = std::acos(dx / diameter);
	auto dyFixed = (1 - std::sin(abFixed)) * radius;

	auto abVar = std::acos(edgeOffset / radius);
	auto dyVar = (1 - std::sin(abVar)) * radius;

	return -dyFixed + dyVar + 0.1;
}
