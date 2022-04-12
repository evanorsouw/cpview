
#include "block.h"

using namespace gui;

Block::Block(QGraphicsItem* parent)
	: Block("", 8, 3, parent)
{
}

Block::Block(const std::string name, double width, double height, QGraphicsItem* parent)
	: UIElement(parent)
{
	setName(name);
	setFixedHeight(height);
	setMinimumWidth(width);
}

void Block::paintComponent(QPainter *painter)
{
	painter->setBrush(innerBrush());
	painter->setPen(outlinePen());
	auto rect = QRectF(
		getLeft() * getScale(),
		getTop() * getScale(),
		getWidth() * getScale(),
		getHeight() * getScale());
	painter->drawRect(rect);
}

