
#ifndef _OR_H_
#define _OR_H_

#include "xor.h"

namespace gui {

class Or : public Xor
{
public:
	Or(QGraphicsItem* parent);

protected:
	void paintComponent(QPainter* painter) override;
};

}
#endif