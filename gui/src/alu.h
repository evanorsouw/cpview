
#ifndef _ALU_H_
#define _ALU_H_

#include "uielement.h"

namespace gui {

class Alu : public UIElement
{
private:
	double _sideRc;

public:
	Alu(QGraphicsItem* parent = nullptr) : Alu(10,5,parent) {}
	Alu(double width, double height, QGraphicsItem* parent = nullptr) : Alu("", width, height, parent) {}
	Alu(const std::string name, double width, double height, QGraphicsItem* parent = nullptr);

protected:
	UIPathElement elementPath(double scale) override;
	double calculateInnerOffset(ConnectionSide side, double edgeOffset) override;
};

}
#endif