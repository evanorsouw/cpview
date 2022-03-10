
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

	void setBoundingRect(QRectF rect) { _boundingRect = rect; }
	void setBoundingRect(double left, double top, double width, double height) { _boundingRect = QRectF(left, top, width, height); }
	double top() const { return boundingRect().left(); }
	double left() const { return boundingRect().top(); }
	double width() const { return boundingRect().width(); }
	double height() const { return boundingRect().height(); }

	// QGraphicsItem overrides
	QRectF boundingRect() const override { return _boundingRect; }
	void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override { }
};

}

#endif
