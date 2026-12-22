#include "Graph.hpp"
#include <cmath>
#include <cstddef>
#include <ios>
#include <stdexcept>

Graph::Graph(const Vector2 &size) : _size(checkSize(size))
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

	for (size_t i = 0; i < this->_points.size(); i++)
	{
		if (this->_points[i] == rounded)
			return;
	}
	std::cout << ">& Point " << point << " added as x: " << std::floor(point[AXIS_X] + 0.5f) << " y:" << std::floor(point[AXIS_Y] + 0.5f) << std::endl;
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

bool	Graph::isAPointHere(int x, int y) const
{
	const Vector2 *p;

	p = findPoint(x, y);
	if (p && (*p) == Vector2(x, y))
		return (true);
	return (false);
}

const Graph::Vector2 &Graph::checkSize(const Vector2 &size)
{
	const float		axes[2] = { size[AXIS_X], size[AXIS_Y] };

	for (int i = 0; i < 2; i++)
	{
		if (!isFinite(axes[i]))
			throw std::invalid_argument("Graph: size must be a finite number");
		if (axes[i] < 0)
			throw std::out_of_range("Graph: size cannot be negative");
		if (axes[i] < 1)
			throw std::invalid_argument("Graph: size must be at least 1");
		if (axes[i] > MAX_GRAPH_SIZE)
		{
			std::ostringstream	oss;

			oss << "Graph: size exceeds " << MAX_GRAPH_SIZE;
			throw std::out_of_range(oss.str());
		}
	}
	return (size);
}

const Graph::Vector2	*Graph::findPoint(int x, int y) const
{
	Vector2 toFind(x, y);

	for (size_t i = 0; i < this->_points.size(); i++)
	{
		if (this->_points[i] == toFind)
			return (&this->_points[i]);
	}
	return (NULL);
}

void	Graph::printCall(std::string mode) const
{
	if (mode == "PNG")
		printPNG();
	else
		printGraph(mode);
}

void	Graph::printPoints() const
{
	if (this->_points.empty())
	{
		std::cout << ">& Nessun punto aggiunto" << std::endl;
		return ;
	}
	std::cout << ">& Punti aggiunti (" << this->_points.size() << "):" << std::endl;
	for (size_t i = 0; i < this->_points.size(); i++)
		std::cout << ">&   " << this->_points[i] << std::endl;
}

void	Graph::printPNG() const
{
	std::ofstream	oFile("prova.png", std::ios::out | std::ios::binary);

	if (!oFile)
		throw std::runtime_error("PNG: oFile creation not successful");

	const unsigned char PNGSignature[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
	oFile.write(reinterpret_cast<const char *>(PNGSignature), 8);
	
}

void	Graph::printGraph(std::string mode) const
{
	// (void)mode;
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
				graph << whatGraphChar(x, y -1, mode);
				// graph << 'x';
			else
				graph << '.';
		}
		graph << std::endl;
		std::cout << graph.str();
	}
}

std::string	Graph::whatGraphChar(int x, int y, std::string mode) const
{
	if (mode == "Bonus")
	{
		const Vector2 *next = findNextPoint(x, y);
		int nextY = static_cast<int>((*next)[AXIS_Y]);

		if (nextY > y)
			return ("/");
		else if (nextY < y)
			return ("\\");
		else
			return ("_");
	}
	else
		return ("X");
}

const Graph::Vector2	*Graph::findNextPoint(int x, int y) const
{
	const Vector2 *next;

	next = NULL;
	for (size_t i = 0; i < this->_points.size(); i++)
	{
		if (!next && this->_points[i][AXIS_X] > x)
			next = &this->_points[i];
		if (this->_points[i][AXIS_X] > x && this->_points[i][AXIS_X] < (*next)[AXIS_X])
			next = &this->_points[i];
	}
	if (!next)
		next = findPoint(x, y);
	return (next);
}