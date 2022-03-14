#include <algorithm>

#include "uielement.h"

#include <set>

using namespace gui;

UIElement::UIElement(QGraphicsItem* parent)
	: Widget(parent)
	  , _modified(true)
{
}

UIElement& UIElement::configureSide(ConnectionSide side, std::initializer_list<double> sections)
{
	_sections[side] = sections;
	_modified = true;
	return *this;
}

UIElement& UIElement::addConnection(std::shared_ptr<UIConnection> connection, QString name, ConnectionDirection direction, ConnectionSide side, int iSection)
{
	connectionpos p;
	p.connection = connection;
	p.name = name;
	p.direction = direction;
	p.side = side;
	p.iSection = iSection;
	p.inverted = false;
	_connections.push_back(p);

	_modified = true;

	return *this;
}

UIElement& UIElement::invertConnection(std::shared_ptr<UIConnection> connection, bool invert)
{
	for(auto &c : _connections)
	{
		if (c.connection == connection)
		{
			c.inverted = invert;
		}
	}
	return *this;
}

UIElement& UIElement::setPosition(double x, double y)
{
	_x = x;
	_y = y;
	_modified = true;
	return *this;
}

UIElement& UIElement::setAspectRatio(double ar)
{
	_aspectRatio = ar;
	_aspectRatioSet = true;
	_modified = true;
	return *this;
}

UIElement& UIElement::setFixedHeight(double h)
{
	_fixedHeight = h;
	_fixedHeightSet = true;
	_modified = true;
	return *this;
}

UIElement& UIElement::setMinimumWidth(double w)
{
	_minimumWidth = w;
	_modified = true;
	return *this;
}

UIElement& UIElement::setScale(double scale)
{
	_scale = scale;
	_modified = true;
	return *this;
}

double UIElement::relativeWidth() const
{
	const_cast<UIElement*>(this)->calculateDerivedValues();
	return _relativeWidth;
}

double UIElement::relativeHeight() const
{
	const_cast<UIElement*>(this)->calculateDerivedValues();
	return _relativeHeight;
}

QRectF UIElement::innerBoundingBox() const
{
	const_cast<UIElement*>(this)->calculateDerivedValues();
	return _innerBoundingBox;
}

QRectF UIElement::outerBoundingBox() const
{
	const_cast<UIElement*>(this)->calculateDerivedValues();
	return _outerBoundingBox;
}

QPen UIElement::outlinePen()
{
	auto pen = QPen(QColor::fromRgb(0, 0, 0), _scale / 10);
	pen.setCapStyle(Qt::RoundCap);
	pen.setJoinStyle(Qt::RoundJoin);
	return pen;
	//return QPen(QColor::fromRgb(0, 0, 0), 1);
}

QBrush UIElement::innerBrush()
{
	return QBrush(QColor::fromRgb(255, 255, 0));
}

QBrush UIElement::inverterBrush()
{
	return QBrush(QColor::fromRgb(255, 255, 255));
}

QFont UIElement::labelFont()
{
	return QFont("Sans Serif", _scale / 2);
}

void UIElement::calculateDerivedValues()
{
	if (!_modified)
		return;

	_modified = false;

	auto topWidth = relativeSize(ConnectionSide::Top);
	auto bottomWidth = relativeSize(ConnectionSide::Bottom);
	auto leftHeight = relativeSize(ConnectionSide::Left);
	auto rightHeight = relativeSize(ConnectionSide::Right);

	auto width = topWidth > bottomWidth ? topWidth : bottomWidth;
	auto height = leftHeight > rightHeight ? leftHeight : rightHeight;
	auto scaleWidth = 1.0;
	auto scaleHeight = 1.0;

	width = std::max(width, _minimumWidth);
	if (_fixedHeightSet)
	{
		height = std::max(height, _fixedHeight);
	}
	if (_aspectRatioSet)
	{
		auto ar = width / height;
		if (_fixedHeightSet)
		{
			scaleWidth = (ar < _aspectRatio) ? _aspectRatio / ar : ar / _aspectRatio;
		}
		else
		{
			scaleWidth = (ar < _aspectRatio) ? _aspectRatio / ar : 1;
			scaleHeight = (ar < _aspectRatio) ? 1 : ar / _aspectRatio;
		}
	}
	_relativeWidth = width * scaleWidth;
	_relativeHeight = height * scaleHeight;

	_innerBoundingBox = QRectF(_x, _y, _relativeWidth * _scale, _relativeHeight * _scale);
	_outerBoundingBox = QRectF(_x - 1 * _scale, _y - 1 * _scale, (_relativeWidth + 2) * _scale, (_relativeHeight + 2) * _scale);
	setBoundingRect(_outerBoundingBox);

	double scaleSide;
	scaleSide = topWidth > width ? 1 : width / topWidth;
	updateConnectionOffsets(ConnectionSide::Top, scaleSide * scaleWidth);
	scaleSide = bottomWidth > width ? 1 : width / bottomWidth;
	updateConnectionOffsets(ConnectionSide::Bottom, scaleSide * scaleWidth);
	scaleSide = leftHeight > height ? 1 : height / leftHeight;
	updateConnectionOffsets(ConnectionSide::Left, scaleSide * scaleHeight);
	scaleSide = rightHeight > height ? 1 : height / rightHeight;
	updateConnectionOffsets(ConnectionSide::Right, scaleSide * scaleHeight);

}

double UIElement::prepRelativeSize(ConnectionSide side, std::vector<double>& relativeSectionWidths,
                                   std::vector<int>& sectionConnections)
{
	auto it = _sections.find(side);
	if (it == _sections.end())
		return 0;

	relativeSectionWidths = it->second;
	sectionConnections = std::vector<int>(relativeSectionWidths.size());
	for (auto& c : _connections)
	{
		if (c.side != side)
			continue;
		sectionConnections[c.iSection]++;
	}

	auto largestScale = 0.0;
	for (auto i = 0u; i < relativeSectionWidths.size(); ++i)
	{
		auto n = sectionConnections[i];
		if (n == 0)
			continue;
		auto relWidth = relativeSectionWidths[i];
		if (relWidth > 0.0)
		{
			auto scale = n / relWidth;
			largestScale = std::max(largestScale, scale);
		}
	}
	return largestScale;
}

double UIElement::relativeSize(ConnectionSide side)
{
	std::vector<double> relativeSectionWidths;
	std::vector<int> sectionConnections;

	auto relativeControlWidth = 0.0;
	auto largestScale = prepRelativeSize(side, relativeSectionWidths, sectionConnections);
	for (auto i = 0u; i < relativeSectionWidths.size(); ++i)
	{
		relativeControlWidth +=
			(relativeSectionWidths[i] == 0.0)
				? std::max(1, sectionConnections[i])
				: relativeSectionWidths[i] * largestScale;
	}
	return relativeControlWidth;
}

void UIElement::updateConnectionOffsets(ConnectionSide side, double scale)
{
	std::vector<double> relativeSectionWidths;
	std::vector<int> sectionConnections;

	auto largestScale = prepRelativeSize(side, relativeSectionWidths, sectionConnections);

	auto relativeControlWidth = 0.0;
	for (auto i = 0u; i < relativeSectionWidths.size(); ++i)
	{
		auto relativeSectionWidth = (relativeSectionWidths[i] == 0.0)
			                            ? std::max(1, sectionConnections[i])
			                            : relativeSectionWidths[i] * largestScale;
		relativeSectionWidth *= scale;

		auto offsetStart = relativeControlWidth + (relativeSectionWidth - std::max(0, sectionConnections[i] - 1)) / 2;

		auto iConnection = 0u;
		for (auto& c : _connections)
		{
			if (c.side != side || c.iSection != i)
				continue;

			c.edgeOffset = offsetStart + iConnection++;
			c.innerOffset = calculateInnerOffset(side, c.edgeOffset);
		}
		relativeControlWidth += relativeSectionWidth;
	}
}

void UIElement::scaleCalculatedOffsets(double scale, ConnectionSide side)
{
	for (auto& c : _connections)
	{
		if (c.side == side)
		{
			c.edgeOffset *= scale;
		}
	}
}

void UIElement::paintComponent(QPainter* painter)
{
	painter->setPen(outlinePen());
	painter->fillRect(innerBoundingBox(), innerBrush());
}

void UIElement::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
	calculateDerivedValues();

	painter->setRenderHint(QPainter::Antialiasing);
	auto savedTransform = painter->transform();

	paintComponent(painter);

	auto font = labelFont();
	painter->setFont(font);
	QFontMetrics metrics(font);
	painter->setPen(outlinePen());

	auto invertRadius = _scale / 4;
	for (auto& c : _connections)
	{
		double x1, y1, dx, dy, lx, ly, nx = 0, ny = 0, cx, cy;
		auto txt = (!c.connection) ? QString("label") : c.connection->label();
		auto ls = metrics.tightBoundingRect(txt);
		auto ns = metrics.tightBoundingRect(c.name);
		auto rotate = 0.0;
		switch (c.side)
		{
		case ConnectionSide::Top:
			x1 = _innerBoundingBox.left() + c.edgeOffset * _scale;
			y1 = _innerBoundingBox.top() - c.innerOffset * _scale;
			dx = 0;
			dy = -1 * _scale;
			lx = x1 + metrics.descent() + _scale / 8;
			ly = y1 - ls.width() - _scale / 4;
			nx = x1 - ns.width() / 2;
			ny = y1 + ns.height() + _scale / 4;
			rotate = 90;
			if (c.inverted)
			{
				cx = x1;
				cy = y1 - invertRadius;
			}
			break;
		case ConnectionSide::Bottom:
			x1 = _innerBoundingBox.left() + c.edgeOffset * _scale;
			y1 = _innerBoundingBox.bottom() + c.innerOffset * _scale;
			dx = 0;
			dy = 1 * _scale;
			lx = x1 + metrics.descent() + _scale / 8;
			ly = y1 + _scale / 4;
			nx = x1 - ns.width() / 2;
			ny = y1 - _scale / 4;
			rotate = 90;
			if (c.inverted)
			{
				cx = x1;
				cy = y1 + invertRadius;
			}
			break;
		case ConnectionSide::Left:
			x1 = _innerBoundingBox.left() - c.innerOffset * _scale;
			y1 = _innerBoundingBox.top() + c.edgeOffset * _scale;
			dx = -1 * _scale;
			dy = 0;
			lx = x1 - _scale / 4 - ls.width();
			ly = y1 - metrics.descent() - _scale / 8;
			nx = x1 + _scale / 4;
			ny = y1 + ns.height() / 2;
			if (c.inverted)
			{
				cx = x1 - invertRadius;
				cy = y1;
			}
			break;
		case ConnectionSide::Right:
			x1 = _innerBoundingBox.right() + c.innerOffset * _scale;
			y1 = _innerBoundingBox.top() + c.edgeOffset * _scale;
			dx = 1 * _scale;
			dy = 0;
			lx = x1 + _scale / 4;
			ly = y1 - metrics.descent() - _scale / 8;
			nx = x1 - ns.width() - _scale / 4;
			ny = y1 + ns.height() / 2;
			if (c.inverted)
			{
				cx = x1 + invertRadius;
				cy = y1;
			}
			break;
		}
		painter->drawLine(x1, y1, x1 + dx, y1 + dy);
		if (c.inverted)
		{
			painter->setBrush(inverterBrush());
			painter->drawEllipse(QPointF(cx, cy), invertRadius, invertRadius);
		}
		painter->drawText(nx, ny, c.name);

		painter->translate(lx, ly);
		painter->rotate(rotate);
		painter->drawText(0, 0, txt);
		painter->setTransform(savedTransform);
	}
}
