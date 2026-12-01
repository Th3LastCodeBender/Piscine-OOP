#ifndef GRAPH_HPP
# define GRAPH_HPP

#include "../Includes/libs.hpp"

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

		};

	private:

		std::vector<Vector2>	_points;
		Vector2					_size;

		static bool isFinite(float num);

	public:

		Graph(const Vector2 &size);
		~Graph();

		Graph(const Graph &obj);
		Graph &operator=(const Graph &obj);

		void	addPoint(const Vector2 &point);
		void	printGraph();
};

#endif
