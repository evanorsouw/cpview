
#include <QtMath>
#include "or.h"

using namespace gui;

Or::Or(QGraphicsItem* parent)
	: Xor(parent, false)
{
	setFixedHeight(2);
	setMinimumWidth(2);
}
