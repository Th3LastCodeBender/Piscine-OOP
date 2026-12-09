#include "Graph.hpp"
#include <cmath>
#include <cstddef>
#include <iomanip>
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
	{
		if (this->_points[i] == rounded)
			return;
		if (this->_points[i][AXIS_X] == rounded[AXIS_X])	
			throw std::length_error("Only one point per X");
	}
	std::cout << "Point " << point << " added as x: " << std::floor(point[AXIS_X] + 0.5f) << " y:" << std::floor(point[AXIS_Y] + 0.5f) << std::endl;
	this->_points.push_back(rounded);
}

bool	Graph::isFinite(float num)
{
	return (num == num && num - num == 0.0f);
}

static int	countDigits(int n)
{
	int	digits = 1;

	while (n >= 10)
	{
		n /= 10;
		digits++;
	}
	return (digits);
}

bool	Graph::isAPointHere(int x, int y)
{
	size_t size;

	size = this->_points.size();
	while (size > 0)
	{
		if (this->_points[size - 1][AXIS_X] == x &&
			this->_points[size - 1][AXIS_Y] == y)
		{
			// std::cout << "Point x:" << x << "y:" << y << std::endl;
			return (true);
		}
		size--;
	}
	return (false);
}

// void	Graph::printGraph()
// {
// 	for(int y = this->_size[AXIS_Y] + 1; y >= 0; y--)
// 	{
// 		std::ostringstream level;
// 		level << ">& ";
// 		if (y == 0)
// 			level << " ";
// 		else
// 			level << y - 1;

// 		for (int x = 0; x <= this->_size[AXIS_X]; x++)
// 		{
// 			if (y == 0)
// 			 	level << " " << x;
// 			else if (isAPointHere(x, y - 1))
// 				level << " " << 'x';
// 			else
// 			 	level << " .";
// 		}
// 		level << std::endl;
// 		std::cout << level.str();
// 	}
// }

void	Graph::printGraph()
{
	const int	maxX = static_cast<int>(this->_size[AXIS_X]);
	const int	maxY = static_cast<int>(this->_size[AXIS_Y]);
	const int	labelWidth = countDigits(maxY);
	const int	cellWidth = countDigits(maxX);

	for (int y = maxY + 1; y >= 0; y--)
	{
		std::ostringstream graph;
		
		graph << ">& ";
		if (y == 0)
			graph << std::setw(labelWidth) << "";
		else
		 	graph << std::setw(labelWidth) << y - 1;
		
		for (int x = 0; x <= maxX; x++)
		{
			graph << " " << std::setw(cellWidth);
			if (y == 0)
				graph << x;
			else if (isAPointHere(x, y - 1))
				graph << 'x';
			else
				graph << '.';
		}
		graph << std::endl;
		std::cout << graph.str();
	}
}