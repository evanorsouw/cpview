
#include "uiconnection.h"

using namespace gui;

int UIConnection::_internal::_nextId = 1;

UIConnection::UIConnection(ConnectionType type, const QString& label)
{
	_data = std::make_shared<_internal>();
	_data->type = type;
	_data->label = label;
}

UIConnection::UIConnection()
{
}

UIConnection::UIConnection(const UIConnection& rhs)
    : _data(rhs._data)
{
}

void UIConnection::setRoute(std::initializer_list<int> lengths)
{

}

UIElementDraw::UIPathElement UIConnection::elementPath(double scale)
{
	return UIPathElement(false);
}