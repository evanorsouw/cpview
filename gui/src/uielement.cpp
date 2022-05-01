#include <algorithm>

#include "uielement.h"

#include <set>

using namespace gui;

UIElement::UIElement(QGraphicsItem* parent)
	: Widget(parent)
	, _modified(true)
{
	configureSide(ConnectionSide::Top, { 0 });
	configureSide(ConnectionSide::Bottom, { 0 });
	configureSide(ConnectionSide::Left, { 0 });
	configureSide(ConnectionSide::Right, { 0 });
}

UIElement& UIElement::configureSide(ConnectionSide side, std::initializer_list<double> sections)
{
	_sections[side] = sections;
	_modified = true;
	return *this;
}

UIElement& UIElement::addConnection(const UIConnection &connection, QString name, ConnectionDirection direction, ConnectionFlags flags, ConnectionSide side, int iSection)
{
	UIElementConnection p;
	p.connection = connection;
	p.name = name;
	p.direction = direction;
	p.side = side;
	p.iSection = iSection;
	p.flags = flags;
	_connections.push_back(p);

	_modified = true;

	return *this;
}

UIElement& UIElement::route(std::initializer_list<int> lengths)
{
	if (_connections.empty())
		throw std::exception("cannot add route without connection");

	auto& pos = _connections.back();
	pos.connection.setRoute(lengths);

	return *this;
}

UIElement& UIElement::setCenterPosition(double x, double y)
{
	_x = x;
	_y = y;
	_xyPos = xypos::center;
	_modified = true;
	return *this;
}

UIElement& UIElement::setTopLeftPosition(double x, double y)
{
	_x = x;
	_y = y;
	_xyPos = xypos::topleft;
	_modified = true;
	return *this;
}

UIElement& UIElement::setBottomLeftPosition(double x, double y)
{
	_x = x;
	_y = y;
	_xyPos = xypos::bottomleft;
	_modified = true;
	return *this;
}

UIElement& UIElement::setOrientation(Orientation o)
{
	_orientation = o;
	_modified = true;
	return *this;
}

UIElement& UIElement::setName(const std::string& name)
{
	_name = QString::fromStdString(name);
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
	return QFont("Sans Serif", 7.0);
}

QFont UIElement::nameFont()
{
	return QFont("Sans Serif", 9.0, QFont::Bold);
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
	_width = width * scaleWidth;
	_height = height * scaleHeight;

	switch (_xyPos)
	{
	case xypos::center:
		_innerBoundingBox = QRectF(_x - _width / 2, _y - _height / 2, _width, _height);
		break;
	case xypos::topleft:
		_innerBoundingBox = QRectF(_x, _y, _width, _height);
		break;
	case xypos::bottomleft:
		_innerBoundingBox = QRectF(_x, _y - _height, _width, _height);
		break;
	}
	_outerBoundingBox = _innerBoundingBox.adjusted(-1, -1, 1, 1);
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

	auto cx = _innerBoundingBox.center().x();
	auto cy = _innerBoundingBox.center().y();

	QFontMetrics metrics(nameFont());
	auto m = metrics.tightBoundingRect(_name);
	auto nlwidth = m.width() / _scale;
	auto nlheight = m.height() / _scale;
	_matrix.translate(cx, cy);
	switch (_orientation)
	{
	case Orientation::Left:
		_nameAngle = -90;
		_namePosition = QPointF(cx - nlwidth / 2, cy + nlheight / 2);
		_matrix.rotate(-90);
		break;
	case Orientation::Right:
		_nameAngle = 90;
		_namePosition = QPointF(cx - nlwidth / 2, cy + nlheight / 2);
		_matrix.rotate(90);
		break;
	case Orientation::Up:
		_nameAngle = 0;
		_namePosition = QPointF(cx - nlwidth / 2, cy + nlheight / 2);
		break;
	case Orientation::Down:
		_nameAngle = 0;
		_namePosition = QPointF(cx + nlwidth / 2, cy - nlheight / 2);
		_matrix.rotate(180);
		break;
	}
	_matrix.translate(-cx, -cy);
	_namePosition = _matrix.map(_namePosition);
	_namePosition *= _scale;

	metrics = QFontMetrics(labelFont());
	for (auto& c : _connections)
	{
		const double rInvert = 0.25;
		auto txt = (c.connection.isValid()) ? c.connection.label() : QString();
		auto m = metrics.tightBoundingRect(txt);
		auto wlwidth = m.width() / _scale;
		auto wlheight = m.height() / _scale;
		m = metrics.tightBoundingRect(c.name);
		auto dlwidth = m.width() / _scale;
		auto dlheight = m.height() / _scale;

		switch (c.side)
		{
		case ConnectionSide::Top:
			c.wireBegin = QPointF(getLeft() + c.edgeOffset, getTop() - c.innerOffset);
			c.wireEnd = c.wireBegin + QPointF(0, -1);
			switch (_orientation)
			{
			case Orientation::Left:
				c.deviceLabelAngle = 90;
				c.deviceLabelPos = c.wireBegin + QPointF(dlwidth / 2, dlheight - 0.125);
				c.wireLabelAngle = 0;
				c.wireLabelPos = c.wireBegin + QPointF(0.25, -wlwidth - 0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert, 0, rInvert, -rInvert * 2);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(0, -rInvert * 2);
				}
				break;
			case Orientation::Right:
				c.deviceLabelAngle = -90;
				c.deviceLabelPos = c.wireBegin + QPointF(dlwidth / 2, 0.25);
				c.wireLabelAngle = 0;
				c.wireLabelPos = c.wireBegin + QPointF(-0.25, -0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert, 0, rInvert, -rInvert * 2);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(0, -rInvert * 2);
				}
				break;
			case Orientation::Up:
				c.deviceLabelAngle = 0;
				c.deviceLabelPos = c.wireBegin + QPointF(-dlwidth / 2, dlheight + 0.25);
				c.wireLabelAngle = 90;
				c.wireLabelPos = c.wireBegin + QPointF(0.25, -wlwidth - 0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert, 0, rInvert, -rInvert * 2);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(0, -rInvert * 2);
				}
				break;
			case Orientation::Down:
				c.deviceLabelAngle = 0;
				c.deviceLabelPos = c.wireBegin + QPointF(dlwidth / 2, 0.25);
				c.wireLabelAngle = 90;
				c.wireLabelPos = c.wireBegin + QPointF(-0.25, -0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert, 0, rInvert, -rInvert * 2);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(0, -rInvert * 2);
				}
				break;
			}
			break;
		case ConnectionSide::Bottom:
			c.wireBegin = QPointF(getLeft() + c.edgeOffset, getTop() + getHeight() + c.innerOffset);
			c.wireEnd = c.wireBegin + QPointF(0, 1);
			switch (_orientation)
			{
			case Orientation::Left:
				c.deviceLabelAngle = -90;
				c.deviceLabelPos = c.wireBegin + QPointF(-dlwidth / 2, -0.25);
				c.wireLabelAngle = 0;
				c.wireLabelPos = c.wireBegin + QPointF(0.25, 0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert, 0, rInvert, rInvert * 2);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(0, rInvert * 2);
				}
				break;
			case Orientation::Right:
				c.deviceLabelAngle = 90;
				c.deviceLabelPos = c.wireBegin + QPointF(-dlwidth / 2, -0.25);
				c.wireLabelAngle = 0;
				c.wireLabelPos = c.wireBegin + QPointF(-0.25, wlwidth + 0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert, 0, rInvert, rInvert * 2);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(0, rInvert * 2);
				}
				break;
			case Orientation::Up:
				c.deviceLabelAngle = 0;
				c.deviceLabelPos = c.wireBegin + QPointF(-dlwidth / 2, -dlheight + 0.125);
				c.wireLabelAngle = 90;
				c.wireLabelPos = c.wireBegin + QPointF(0.25, 0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert, 0, rInvert, rInvert * 2);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(0, rInvert * 2);
				}
				break;
			case Orientation::Down:
				c.deviceLabelAngle = 0;
				c.deviceLabelPos = c.wireBegin + QPointF(dlwidth / 2, -dlheight - 0.25);
				c.wireLabelAngle = 90;
				c.wireLabelPos = c.wireBegin + QPointF(-0.25, wlwidth + 0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert, 0, rInvert, rInvert * 2);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(0, rInvert * 2);
				}
				break;
			}
			break;
		case ConnectionSide::Left:
			c.wireBegin = QPointF(getLeft() - c.innerOffset, getTop() + c.edgeOffset);
			c.wireEnd = c.wireBegin + QPointF(-1, 0);
			switch (_orientation)
			{
			case Orientation::Left:
				c.deviceLabelAngle = 0;
				c.deviceLabelPos = c.wireBegin + QPointF(0.25, -dlwidth / 2);
				c.wireLabelAngle = 90;
				c.wireLabelPos = c.wireBegin + QPointF(-0.25, 0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert * 2, -rInvert, 0, rInvert);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(-rInvert * 2, 0);
				}
				break;
			case Orientation::Right:
				c.deviceLabelAngle = -0;
				c.deviceLabelPos = c.wireBegin + QPointF(dlheight + 0.25, dlwidth / 2);
				c.wireLabelAngle = 90;
				c.wireLabelPos = c.wireBegin + QPointF(-wlwidth - 0.25, -0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert * 2, -rInvert, 0, rInvert);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(-rInvert * 2, 0);
				}
				break;
			case Orientation::Up:
				c.deviceLabelAngle = 90;
				c.deviceLabelPos = c.wireBegin + QPointF(0.25, -dlwidth / 2);
				c.wireLabelAngle = 0;
				c.wireLabelPos = c.wireBegin + QPointF(-wlwidth - 0.125, -wlheight);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert * 2, -rInvert, 0, rInvert);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(-rInvert * 2, 0);
				}
				break;
			case Orientation::Down:
				c.deviceLabelAngle = 90;
				c.deviceLabelPos = c.wireBegin + QPointF(dlheight + 0.25, dlwidth / 2);
				c.wireLabelAngle = 0;
				c.wireLabelPos = c.wireBegin + QPointF(-0.125, 0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(-rInvert * 2, -rInvert, 0, rInvert);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(-rInvert * 2, 0);
				}
				break;
			}
			break;
		case ConnectionSide::Right:
			c.wireBegin = QPointF(getLeft() + getWidth() + c.innerOffset, getTop() + c.edgeOffset);
			c.wireEnd = c.wireBegin + QPointF(1, 0);
			switch (_orientation)
			{
			case Orientation::Left:
				c.deviceLabelAngle = 0;
				c.deviceLabelPos = c.wireBegin + QPointF(-dlheight - 0.25, -dlwidth / 2);
				c.wireLabelAngle = 90;
				c.wireLabelPos = c.wireBegin + QPointF(wlwidth + 0.25, 0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(0, -rInvert, rInvert * 2, rInvert);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(rInvert * 2, 0);
				}
				break;
			case Orientation::Right:
				c.deviceLabelAngle = 0;
				c.deviceLabelPos = c.wireBegin + QPointF(-0.25, dlwidth / 2);
				c.wireLabelAngle = 90;
				c.wireLabelPos = c.wireBegin + QPointF(0.25, -0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(0, -rInvert, rInvert * 2, rInvert);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(rInvert * 2, 0);
				}
				break;
			case Orientation::Up:
				c.deviceLabelAngle = -90;
				c.deviceLabelPos = c.wireBegin + QPointF(-0.25, dlwidth / 2);
				c.wireLabelAngle = 0;
				c.wireLabelPos = c.wireBegin + QPointF(0.25, -wlheight / 2);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(0, -rInvert, rInvert * 2, rInvert);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(rInvert * 2, 0);
				}
				break;
			case Orientation::Down:
				c.deviceLabelAngle = 90;
				c.deviceLabelPos = c.wireBegin + QPointF(-0.25, dlwidth / 2);
				c.wireLabelAngle = 0;
				c.wireLabelPos = c.wireBegin + QPointF(wlwidth + 0.25, 0.25);
				c.invertRect = QRectF(c.wireBegin, c.wireBegin).adjusted(0, -rInvert, rInvert * 2, rInvert);
				if (c.flags & ConnectionFlags::Inverted)
				{
					c.wireLabelPos += QPointF(rInvert * 2, 0);
				}
				break;
			}
			break;
		}

		c.wireBegin = _matrix.map(c.wireBegin);
		c.wireEnd = _matrix.map(c.wireEnd);
		c.deviceLabelPos = _matrix.map(c.deviceLabelPos);
		c.wireLabelPos = _matrix.map(c.wireLabelPos);
		c.invertRect = _matrix.mapRect(c.invertRect);

		c.wireBegin *= _scale;
		c.wireEnd *= _scale;
		c.deviceLabelPos *= _scale;
		c.wireLabelPos *= _scale;
		c.invertRect = QRectF(c.invertRect.topLeft() * _scale, c.invertRect.bottomRight() * _scale);
	}
}

double UIElement::prepRelativeSize(ConnectionSide side, std::vector<double>& relativeSectionWidths, std::vector<int>& sectionConnections)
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

void UIElement::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
	calculateDerivedValues();

	painter->setRenderHint(QPainter::Antialiasing);
	painter->save();
	painter->translate(getCenterPosition() * getScale());
	switch (_orientation)
	{
	case Orientation::Down:
		painter->rotate(180);
		break;
	case Orientation::Up:
		break;
	case Orientation::Right:
		painter->rotate(90);
		break;
	case Orientation::Left:
		painter->rotate(-90);
		break;
	}
	auto path = elementPath(getScale());
	painter->setPen(outlinePen());
	painter->translate(-getCenterPosition() * getScale());
	painter->setBrush(path.filled() ? innerBrush() : QBrush(QColor(0, 0, 0, 0)));
	painter->drawPath(path);
	painter->restore();

	painter->save();
	painter->setFont(nameFont());
	painter->translate(_namePosition);
	painter->rotate(_nameAngle);
	painter->drawText(0, 0, _name);
	painter->restore();

	painter->setFont(labelFont());
	painter->setPen(outlinePen());
	painter->setBrush(inverterBrush());

	for (auto& c : _connections)
	{
		painter->drawLine(c.wireBegin, c.wireEnd);
		if (c.flags & ConnectionFlags::Inverted)
		{
			painter->drawEllipse(c.invertRect);
		}
		painter->save();
		painter->translate(c.deviceLabelPos);
		painter->rotate(c.deviceLabelAngle);
		painter->drawText(0, 0, c.name);
		painter->restore();

		if (c.connection.isValid() && c.connection.label() != "")
		{
			painter->save();
			painter->translate(c.wireLabelPos);
			painter->rotate(c.wireLabelAngle);
			painter->drawText(0, 0, c.connection.label());
			painter->restore();
		}
	}
}

