
#ifndef _MUX_H_
#define _MUX_H_

#include "uielement.h"

namespace gui {

class Mux : public UIElement
{
private:
	double _sideCoef;

public:
	Mux(QGraphicsItem* parent);

protected:
	void paintComponent(QPainter* painter) override;
	double calculateInnerOffset(ConnectionSide side, double edgeOffset) override;
};

}
#endif