
#ifndef _AND_H_
#define _AND_H_

#include "uielement.h"

namespace gui {

class And : public UIElement
{
public:
	And(QGraphicsItem* parent = nullptr);

protected:
	void paintComponent(QPainter* painter) override;
};

}
#endif