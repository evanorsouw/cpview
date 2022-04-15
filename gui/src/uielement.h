
#ifndef _UIELEMENT_H
#define _UIELEMENT_H

#include <memory>
#include <string>
#include <vector>

#include "uiconnection.h"
#include "uiorientation.h"
#include "widget.h"

namespace gui
{

enum class ConnectionSide { Top, Left, Right, Bottom };
enum class ConnectionDirection { In, Out };
enum class ConnectionFlags: uint { None = 0x00, Inverted = 0x01, Clocked = 0x02 };

inline ConnectionFlags operator | (ConnectionFlags lhs, ConnectionFlags rhs)
{
	return static_cast<ConnectionFlags>(static_cast<uint>(lhs) | static_cast<uint>(rhs));
}

inline bool operator & (ConnectionFlags lhs, ConnectionFlags rhs)
{
	return (static_cast<uint>(lhs) & static_cast<uint>(rhs)) != 0;
}

class UIElement : public Widget
{
private:
	struct connectionpos
	{
		UIConnection connection;
		QString name;
		ConnectionDirection direction;
		ConnectionSide side;
		uint iSection;
		ConnectionFlags flags;
		double edgeOffset;
		double innerOffset;

		QPointF wireBegin;
		QPointF wireEnd;
		QPointF deviceLabelPos;
		QPointF wireLabelPos;
		double wireLabelAngle;
		double deviceLabelAngle;
		QRectF invertRect;
	};
	enum class xypos { center, topleft, bottomleft } _xyPos;
	double _x = 0;
	double _y = 0;
	QString _name;
	double _aspectRatio = 0;
	bool _aspectRatioSet = false;
	double _fixedHeight = 0.0;
	bool _fixedHeightSet = false;
	double _minimumWidth = 1;
	Orientation _orientation = Orientation::Up;
	inline static const double _scale = 20.0;
	std::map<ConnectionSide, std::vector<double>> _sections;
	std::vector<connectionpos> _connections;
	bool _modified;
	double _width;
	double _height;
	QRectF _innerBoundingBox;  // unscaled unrotated boundingbox 
	QRectF _outerBoundingBox;
	QTransform _matrix;
	QPointF _namePosition;
	double _nameAngle;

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
	UIElement(QGraphicsItem* parent);
	virtual ~UIElement() {}

	UIElement& setCenterPosition(double x, double y);
	UIElement& setCenterPosition(QPointF p) { return setCenterPosition(p.x(), p.y()); }
	UIElement& setTopLeftPosition(double x, double y);
	UIElement& setTopLeftPosition(QPointF p) { return setTopLeftPosition(p.x(), p.y()); }
	UIElement& setBottomLeftPosition(double x, double y);
	UIElement& setBottomLeftPosition(QPointF p) { return setBottomLeftPosition(p.x(), p.y()); }
	UIElement& setOrientation(Orientation o);

	QTransform matrix() const { return _matrix; }

	static double getScale() { return _scale; }
	QRectF innerBoundingBox() const;
	QRectF outerBoundingBox() const;
	QPointF getCenterPosition() const { return innerBoundingBox().center(); }
	QPointF getCenterPosition(double ox, double oy) const { return innerBoundingBox().center() + QPointF(ox, oy); }
	double getCenterX() const { return innerBoundingBox().center().x(); }
	double getCenterY() const { return innerBoundingBox().center().y(); }
	double getWidth() const { return innerBoundingBox().width(); }
	double getHeight() const { return innerBoundingBox().height(); }
	double getLeft() const { return innerBoundingBox().left(); }
	double getRight() const { return innerBoundingBox().right(); }
	double getTop() const { return innerBoundingBox().top(); }
	double getBottom() const { return innerBoundingBox().bottom(); }
	QPointF getTopLeft() const { return innerBoundingBox().topLeft(); }
	QPointF getTopLeft(double ox, double oy) const { return innerBoundingBox().topLeft() + QPointF(ox, oy); }
	QPointF getTopCenter() const { return innerBoundingBox().topLeft() + QPointF(getWidth()/2, 0); }
	QPointF getTopCenter(double ox, double oy) const { return innerBoundingBox().topLeft() + +QPointF(getWidth() / 2 + ox, oy); }
	QPointF getTopRight() const { return innerBoundingBox().topRight(); }
	QPointF getTopRight(double ox, double oy) const { return innerBoundingBox().topRight() + QPointF(ox, oy); }
	QPointF getBottomLeft() const { return innerBoundingBox().bottomLeft(); }
	QPointF getBottomLeft(double ox, double oy) const { return innerBoundingBox().bottomLeft() + QPointF(ox, oy); }
	QPointF getBottomRight() const { return innerBoundingBox().bottomRight(); }
	QPointF getBottomRight(double ox, double oy) const { return innerBoundingBox().bottomRight() + QPointF(ox, oy); }

	UIElement& configureSide(ConnectionSide side, std::initializer_list<double> sections);
	UIElement& addConnection(const UIConnection& connection, QString name, ConnectionDirection direction, ConnectionSide side, int iSection = 0)
	{
		return addConnection(connection, name, direction, ConnectionFlags::None, side, iSection);
	}
	UIElement& addConnection(const UIConnection& connection, QString name, ConnectionDirection direction, ConnectionFlags flags, ConnectionSide side, int iSection=0);

protected:
	UIElement& setName(const std::string& name);
	UIElement& setAspectRatio(double ar);
	UIElement& setFixedHeight(double h);
	UIElement& setMinimumWidth(double w);

	QPen outlinePen();
	QBrush innerBrush();
	QBrush inverterBrush();
	QFont labelFont();
	QFont nameFont();

	// QGraphicsItems overrides
	void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget);

protected:
	virtual double calculateInnerOffset(ConnectionSide side, double edgeOffset) { return 0.0; }
	virtual UIPathElement elementPath(double scale);

private:
	void calculateDerivedValues();
	double prepRelativeSize(ConnectionSide side, std::vector<double>& relativeSectionWidths, std::vector<int>& sectionConnections);
	double relativeSize(ConnectionSide side);
	void updateConnectionOffsets(ConnectionSide side, double scale);
	void scaleCalculatedOffsets(double scale, ConnectionSide side);
};

}

#endif
