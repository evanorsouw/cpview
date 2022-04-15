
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

UIElement::UIPathElement Block::elementPath(double scale)
{
	UIPathElement path(true);
	path.moveTo(getTopLeft() * scale);
	path.lineTo(getTopRight() * scale);
	path.lineTo(getBottomRight() * scale);
	path.lineTo(getBottomLeft() * scale);
	path.closeSubpath();
	return { path };
}

