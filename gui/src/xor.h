
#ifndef _XOR_H_
#define _XOR_H_

#include "uielement.h"

namespace gui {

class Xor : public UIElement
{
private:
	const double _curveDistanceFactor = 1.2;
	bool _isXor;

protected:
	Xor(QGraphicsItem* parent, bool isXor);

public:
	Xor(QGraphicsItem* parent = nullptr) : Xor(parent, true) {}

protected:
	UIPathElement elementPath(double scale) override;
	double calculateInnerOffset(ConnectionSide side, double edgeOffset) override;
	void doPaint(QPainter* painter, bool asXor);
};

}
#endif