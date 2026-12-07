#ifndef GRAPH_HPP
# define GRAPH_HPP

#include "../Includes/libs.hpp"
#include <vector>

class Graph
{
	public:

		class Vector2
		{
			private:

				float _x;
				float _y;

			public:

				Vector2(float x, float y);
				~Vector2();

				Vector2(const Vector2 &obj);
				Vector2	&operator=(const Vector2 &obj);
				float		operator[](char c) const;
				bool		operator==(const Vector2 &other) const;
				bool		operator!=(const Vector2 &other) const;
				float		getX() const;
				float		getY() const;
				std::string	toString() const;

		};

	private:

		std::vector<Vector2>		_points;
		std::vector<std::string>	_grapMatrix;
		Vector2						_size;

		static	bool	isFinite(float num);
		bool			isAPointHere(int x, int y);

	public:

		Graph(const Vector2 &size);
		~Graph();

		Graph(const Graph &obj);
		Graph &operator=(const Graph &obj);

		void	addPoint(const Vector2 &point);
		void	printGraph();
};

std::ostream	&operator<<(std::ostream &os, const Graph::Vector2 &vec);

#endif
