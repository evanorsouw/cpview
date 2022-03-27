
#ifndef _CONNECTION_H_
#define _CONNECTION_H_

#include "uielement.h"

namespace gui {

class Connection : public Widget
{
public:
	Connection(QGraphicsItem* parent = nullptr);

protected:
	// QGraphicsItems overrides
	void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget);
};

}
#endif