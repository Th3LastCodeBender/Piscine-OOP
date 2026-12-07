#include "Graph.hpp"
#include <cstddef>
#include <sstream>
#include <string>
#include <vector>

Graph::Graph(const Vector2 &size) : _size(size)
{
	DBG_MSG("Graph constructor called");
}

Graph::Graph(const Graph &obj) : _points(obj._points), _size(obj._size)
{
	DBG_MSG("Graph copy constructor called");
}

Graph &Graph::operator=(const Graph &obj)
{
	DBG_MSG("Graph copy operator called");
	if (this != &obj)
	{
		this->_points = obj._points;
		this->_size = obj._size;
	}
	return (*this);
}

Graph::~Graph()
{
	DBG_MSG("Graph destructor called");
}

void	Graph::addPoint(const Vector2 &point)
{
	if (!isFinite(point[AXIS_X]) || !isFinite(point[AXIS_Y]))
		throw std::invalid_argument("addPoint: coordinates must be finite numbers");

	Vector2 rounded(std::floor(point[AXIS_X] + 0.5f), std::floor(point[AXIS_Y] + 0.5f));

	if (rounded[AXIS_X] < 0 || rounded[AXIS_X] > this->_size[AXIS_X] ||
		rounded[AXIS_Y] < 0 || rounded[AXIS_Y] > this->_size[AXIS_Y])
		throw std::out_of_range("addPoint: point " + point.toString() + " is outside the graph");

	for (std::vector<Vector2>::size_type i = 0; i < this->_points.size(); i++)
		if (this->_points[i] == rounded)
			return;
	this->_points.push_back(rounded);
}

bool	Graph::isFinite(float num)
{
	return (num == num && num - num == 0.0f);
}

bool	Graph::isAPointHere(int x, int y)
{
	size_t size;

	size = this->_points.size();
	while (size > 0)
	{
		if (this->_points[size][AXIS_X] == x &&
			this->_points[size][AXIS_Y] == y)
			return (true);
		size--;
	}
	return (false);
}

void	Graph::printGraph()
{
	for(int y = this->_size[AXIS_Y]; y >= 0; y--)
	{
		std::ostringstream level;
		level << y;

		for (int x = 1; x <= this->_size[AXIS_X]; x++)
		{
			if (y == 0)
			 	level << " " << x;
			else if (isAPointHere(x, y))
				level << " " << 'x';
			else
			 	level << " ";
		}
		level << std::endl;
		std::cout << level.str();
	}
}