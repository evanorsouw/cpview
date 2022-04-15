
#ifndef _BLOCK_H_
#define _BLOCK_H_

#include "uielement.h"

namespace gui {

class Block : public UIElement
{
public:
	Block(QGraphicsItem* parent = nullptr);
	Block(double width, double height, QGraphicsItem* parent = nullptr) :
	    Block("", width, height, parent) {}
	Block(const std::string name, double width, double height, QGraphicsItem* parent = nullptr);

protected:
	UIPathElement elementPath(double scale) override;
};

}
#endif