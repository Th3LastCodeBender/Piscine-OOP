#include "Graph.hpp"

Graph::Vector2::Vector2(float x, float y) : _x(x), _y(y)
{
	DBG_MSG("Vector2 constructor called");
}

Graph::Vector2::Vector2(const Vector2 &obj) : _x(obj._x), _y(obj._y)
{
	DBG_MSG("Vector2 copy constructor called");
	_x = obj._x;
	_y = obj._y;
}

float Graph::Vector2::getX() const
{
	return(this->_x);
}

float Graph::Vector2::getY() const
{
	return(this->_y);
}

Graph::Vector2 &Graph::Vector2::operator=(const Vector2 &obj)
{
	DBG_MSG("Vector2 copy assignment operator called");
	if (this != &obj)
	{
		_x = obj._x;
		_y = obj._y;
	}
	return (*this);
}

float	Graph::Vector2::operator[](char c) const
{
	DBG_MSG("Vector2 [index] operator called");

	if (c == 'x')
		return (this->_x);
	if (c == 'y')
		return (this->_y);

	throw std::out_of_range("Vector2: index must be 'x' or 'y'");
}

bool Graph::Vector2::operator==(const Vector2 &other) const
{
	return (this->_x == other._x && this->_y == other._y);
}

bool Graph::Vector2::operator!=(const Vector2 &other) const
{
	return (!(*this == other));
}

Graph::Vector2::~Vector2()
{
	DBG_MSG("Vector2 destructor called");
}

std::string	Graph::Vector2::toString() const
{
	std::ostringstream	oss;

	oss << "(" << this->_x << ", " << this->_y << ")";
	return (oss.str());
}

std::ostream	&operator<<(std::ostream &os, const Graph::Vector2 &vec)
{
	os << "(" << vec[AXIS_X] << ", " << vec[AXIS_Y] << ")";
	return (os);
}
