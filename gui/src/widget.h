
#ifndef _WIDGET_H
#define _WIDGET_H

#include <QObject>
#include <QGraphicsItem>
#include <QPainter>

#include "uiconnection.h"

namespace gui
{

class Widget : public QObject, public QGraphicsItem
{
	Q_OBJECT

private:
	QRectF _boundingRect;

public:
	Widget(QGraphicsItem* parent)
		: QGraphicsItem(parent)
	{}

	// QGraphicsItem overrides
	QRectF boundingRect() const override { return _boundingRect; }
	void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override { }

protected:
	void setBoundingRect(QRectF rect) { _boundingRect = rect; }
};

}

#endif
