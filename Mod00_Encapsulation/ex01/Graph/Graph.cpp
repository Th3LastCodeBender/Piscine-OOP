#include "Graph.hpp"
#include "../Includes/libs.hpp"
#include <stdexcept>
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
	if (!isFinite(point[X]) || !isFinite(point[Y]))
		throw std::invalid_argument("addPoint: coordinates must be finite numbers");

	Vector2 rounded(std::floor(point[X] + 0.5f), std::floor(point[Y] + 0.5f));

	if (rounded[X] < 0 || rounded[X] >= this->_size[X] || 
		rounded[Y] < 0 || rounded[Y] >= this->_size[Y])
		throw std::out_of_range("addPoint: point is outside the graph");

	for (std::vector<Vector2>::size_type i = 0; i < this->_points.size(); i++)
		if (this->_points[i] == rounded)
			return;
	this->_points.push_back(rounded);
}

bool Graph::isFinite(float num)
{
	return (num == num && num - num == 0.0f);
}