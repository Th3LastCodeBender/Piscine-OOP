#include "Graph/Graph.hpp"
#include <exception>

int main()
{
	Graph graph_1(Graph::Vector2(8.0f,8.0f));

	try
	{
		graph_1.addPoint(Graph::Vector2(2.3f, 4.6f));
		graph_1.addPoint(Graph::Vector2(5.3f, 2.6f));
		graph_1.addPoint(Graph::Vector2(8.3f, 2.6f));
	}
	catch(std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	graph_1.printGraph();
}