
#include <QtMath>
#include "or.h"

using namespace gui;

Or::Or(QGraphicsItem* parent)
	: Xor(parent)
{
	setFixedHeight(2);
}

void Or::paintComponent(QPainter* painter)
{
	doPaint(painter, false);
}
