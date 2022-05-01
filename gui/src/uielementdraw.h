
#ifndef _UIELEMENTDRAW_H
#define _UIELEMENTDRAW_H

#include <qpainterpath.h>

#include "connectionside.h"

namespace gui
{

class UIElementDraw
{
protected:
	class UIPathElement : public QPainterPath
	{
	private:
		bool _filled;
	public:
		UIPathElement(const UIPathElement& rhs) = default;
		UIPathElement(bool filled) : _filled(filled) {}
		bool filled() const { return _filled; }
	};

public:
	virtual ~UIElementDraw() {}

protected:
	virtual double calculateInnerOffset(ConnectionSide side, double edgeOffset) { return 0.0; }
	virtual UIPathElement elementPath(double scale) { return UIPathElement(false); }

};

}

#endif
