
#ifndef _ALU_H_
#define _ALU_H_

#include "uielement.h"

namespace gui {

class Alu : public UIElement
{
private:
	double _sideRc;

public:
	Alu(QGraphicsItem* parent);

protected:
	void paintComponent(QPainter* painter) override;
	double calculateInnerOffset(ConnectionSide side, double edgeOffset) override;
};

}
#endif