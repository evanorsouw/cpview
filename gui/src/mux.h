
#ifndef _MUX_H_
#define _MUX_H_

#include "uielement.h"

namespace gui {

class Mux : public UIElement
{
private:
	double _sideCoef;

public:
	Mux(QGraphicsItem* parent = nullptr);
	Mux(double width, double height, QGraphicsItem* parent = nullptr)
	    : Mux("", width, height, parent) {}
	Mux(const std::string name, double width, double height, QGraphicsItem* parent = nullptr);

protected:
	UIPathElement elementPath(double scale) override;
	double calculateInnerOffset(ConnectionSide side, double edgeOffset) override;
};

}
#endif