
#ifndef _BUFFER_H_
#define _BUFFER_H_

#include "uielement.h"

namespace gui {

class Buffer : public UIElement
{
public:
	Buffer(QGraphicsItem* parent);

protected:
	UIPathElement elementPath(double scale) override;
};

}
#endif