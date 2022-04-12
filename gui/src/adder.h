
#ifndef _ADDER_H_
#define _ADDER_H_

#include "uielement.h"

namespace gui {

class Adder : public UIElement
{
public:
	Adder(double diamter = 2.0, QGraphicsItem* parent = nullptr);

protected:
	void paintComponent(QPainter* painter) override;
	double calculateInnerOffset(ConnectionSide side, double edgeOffset) override;
};

}
#endif