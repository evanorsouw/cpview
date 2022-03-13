
#ifndef _CLOCKEDLATCH_H_
#define _CLOCKEDLATCH_H_

#include "uielement.h"

namespace gui {

class ClockedLatch : public UIElement
{
public:
	ClockedLatch(QGraphicsItem* parent);

protected:
	virtual void paintComponent(QPainter* painter) override;

};

}
#endif