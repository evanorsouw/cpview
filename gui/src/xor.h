
#ifndef _XOR_H_
#define _XOR_H_

#include "uielement.h"

namespace gui {

class Xor : public UIElement
{
	const double _curveDistanceFactor = 1.2;

public:
	Xor(QGraphicsItem* parent);

protected:
	void paintComponent(QPainter* painter) override;
	double calculateInnerOffset(ConnectionSide side, double edgeOffset) override;
	void doPaint(QPainter* painter, bool asXor);
};

}
#endif