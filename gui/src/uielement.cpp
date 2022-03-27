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
	connectionpos p;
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
	return QFont("Sans Serif", 4);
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

void UIElement::paintComponent(QPainter* painter)
{
	painter->setPen(outlinePen());
	painter->fillRect(innerBoundingBox(), innerBrush());
}

void UIElement::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
	calculateDerivedValues();

	switch (_orientation)
	{
	case Orientation::Left:
		painter->translate(getCenterPosition() * _scale);
		painter->rotate(-90);
		painter->translate(getCenterPosition() * -_scale);
		break;
	case Orientation::Right:
		painter->translate(getCenterPosition() * _scale);
		painter->rotate(90);
		painter->translate(getCenterPosition() * -_scale);
		break;
	case Orientation::Up:
		break;
	case Orientation::Down:
		painter->translate(getCenterPosition() * _scale);
		painter->rotate(180);
		painter->translate(getCenterPosition() * -_scale);
		break;
	}

	painter->setRenderHint(QPainter::Antialiasing);
	auto savedTransform = painter->transform();

	paintComponent(painter);

	auto font = labelFont();
	painter->setFont(font);
	QFontMetrics metrics(font);
	auto descent = metrics.descent() / _scale;
	painter->setPen(outlinePen());

	auto invertRadius = 0.25;
	for (auto& c : _connections)
	{
		double x1, y1, dx, dy, lx, ly, nx = 0, ny = 0, cx, cy;
		auto txt = (!c) ? QString() : c.connection.label();
		auto m = metrics.tightBoundingRect(txt);
		auto lwidth = m.width() / _scale;
		m = metrics.tightBoundingRect(c.name);
		auto nwidth = m.width() / _scale;
		auto nheight = m.height() / _scale;
		auto rotate = 0.0;
		switch (c.side)
		{
		case ConnectionSide::Top:
			x1 = getLeft() + c.edgeOffset;
			y1 = getTop() - c.innerOffset;
			dx = 0;
			dy = -1;
			lx = x1 + descent + 0.125;
			ly = y1 - lwidth - 0.25;
			nx = x1 - nwidth / 2;
			ny = y1 + nheight + 0.25;
			rotate = 90;
			if (c.flags & ConnectionFlags::Inverted)
			{
				cx = x1;
				cy = y1 - invertRadius;
				ly -= invertRadius * 2;
			}
			break;
		case ConnectionSide::Bottom:
			x1 = getLeft() + c.edgeOffset;
			y1 = getTop() + getHeight() + c.innerOffset;
			dx = 0;
			dy = 1;
			lx = x1 + descent + 0.125;
			ly = y1 + 0.25;
			nx = x1 - nwidth / 2;
			ny = y1 - 0.25;
			rotate = 90;
			if (c.flags & ConnectionFlags::Inverted)
			{
				cx = x1;
				cy = y1 + invertRadius;
				ly += invertRadius * 2;
			}
			break;
		case ConnectionSide::Left:
			x1 = getLeft() - c.innerOffset;
			y1 = getTop() + c.edgeOffset;
			dx = -1;
			dy = 0;
			lx = x1 - 0.25 - lwidth;
			ly = y1 - descent - 0.125;
			nx = x1 + 0.25;
			ny = y1 + nheight / 2;
			if (c.flags & ConnectionFlags::Inverted)
			{
				cx = x1 - invertRadius;
				cy = y1;
				lx += invertRadius * 2;
			}
			break;
		case ConnectionSide::Right:
			x1 = getLeft() + getWidth() + c.innerOffset;
			y1 = getTop() + c.edgeOffset;
			dx = 1;
			dy = 0;
			lx = x1 + 0.25;
			ly = y1 - descent - 0.125;
			nx = x1 - nwidth - 0.25;
			ny = y1 + nheight / 2;
			if (c.flags & ConnectionFlags::Inverted)
			{
				cx = x1 + invertRadius;
				cy = y1;
				lx -= invertRadius * 2;
			}
			break;
		}
		painter->drawLine(x1 * _scale, y1 * _scale, (x1 + dx) * _scale, (y1 + dy) * _scale);
		if (c.flags & ConnectionFlags::Inverted)
		{
			painter->setBrush(inverterBrush());
			painter->drawEllipse(QPointF(cx * _scale, cy * _scale), invertRadius * _scale, invertRadius * _scale);
		}
		painter->drawText(QPointF(nx * _scale, ny * _scale), c.name);
		painter->translate(lx * _scale, ly * _scale);
		painter->rotate(rotate);
		painter->drawText(0, 0, txt);
		painter->setTransform(savedTransform);
	}
}

