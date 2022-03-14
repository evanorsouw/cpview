
#ifndef _UIELEMENT_H
#define _UIELEMENT_H

#include <memory>
#include <string>
#include <vector>

#include "uiconnection.h"
#include "widget.h"

namespace gui
{

enum class ConnectionSide { Top, Left, Right, Bottom };
enum class ConnectionDirection { In, Out };

class UIElement : public Widget
{
private:
	struct connectionpos
	{
		std::shared_ptr<UIConnection> connection;
		QString name;
		ConnectionDirection direction;
		ConnectionSide side;
		uint iSection;
		bool inverted;
		double edgeOffset;
		double innerOffset;
	};
	double _x = 0;
	double _y = 0;
	double _aspectRatio = 0;
	bool _aspectRatioSet = false;
	double _fixedHeight = 0.0;
	bool _fixedHeightSet = false;
	double _minimumWidth = 1;
	double _scale = 10;
	std::map<ConnectionSide, std::vector<double>> _sections;
	std::vector<connectionpos> _connections;
	bool _modified;
	double _relativeWidth;
	double _relativeHeight;
	QRectF _innerBoundingBox;
	QRectF _outerBoundingBox;

	static QPen _defaultPen;
	static QBrush _innerBrush;
	static QFont _labelFont;

public:
	UIElement(QGraphicsItem* parent);
	virtual ~UIElement() {}

	UIElement& setPosition(double x, double y);
	UIElement& setPosition(QPointF p) { return setPosition(p.x(), p.y()); }
	UIElement& setScale(double scale);
	double getScale() { return _scale; }

protected:
	UIElement& setAspectRatio(double ar);
	UIElement& setFixedHeight(double h);
	UIElement& setMinimumWidth(double w);

	UIElement& configureSide(ConnectionSide side, std::initializer_list<double> sections);
	UIElement& addConnection(std::shared_ptr<UIConnection> connection, QString name, ConnectionDirection direction, ConnectionSide side, int iSection = 0);
	UIElement& invertConnection(std::shared_ptr<UIConnection> connection, bool invert = true);

	double relativeWidth() const;
	double relativeHeight() const;
	QRectF innerBoundingBox() const;
	QRectF outerBoundingBox() const;

	QPen outlinePen();
	QBrush innerBrush();
	QBrush inverterBrush();
	QFont labelFont();

	// QGraphicsItems overrides
	void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget);

protected:
	virtual double calculateInnerOffset(ConnectionSide side, double edgeOffset) { return 0.0; }
	virtual void paintComponent(QPainter* painter);

private:
	void calculateDerivedValues();
	double prepRelativeSize(ConnectionSide side, std::vector<double>& relativeSectionWidths, std::vector<int>& sectionConnections);
	double relativeSize(ConnectionSide side);
	void updateConnectionOffsets(ConnectionSide side, double scale);
	void scaleCalculatedOffsets(double scale, ConnectionSide side);
};

}

#endif
