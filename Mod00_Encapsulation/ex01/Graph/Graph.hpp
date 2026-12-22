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
				const float	&operator[](char c) const;
				bool		operator==(const Vector2 &other) const;
				bool		operator!=(const Vector2 &other) const;
				const float	&getX() const;
				const float	&getY() const;
				std::string	toString() const;

		};

	private:

		std::vector<Vector2>		_points;
		Vector2						_size;

		static	bool			isFinite(float num);
		bool					isAPointHere(int x, int y) const;
		static const Vector2	&checkSize(const Vector2 &size);
		const Vector2			*findNextPoint(int x, int y) const;
		const Vector2			*findPoint(int x, int y) const;
		void					printGraph(std::string mode) const;
		void					printPNG() const;
		std::string				whatGraphChar(int x, int y, std::string mode) const;

	public:

		Graph(const Vector2 &size);
		~Graph();

		Graph(const Graph &obj);
		Graph &operator=(const Graph &obj);

		void		addPoint(const Vector2 &point);
		void		printCall(std::string mode) const;
		void		printPoints() const;
};

std::ostream	&operator<<(std::ostream &os, const Graph::Vector2 &vec);

#endif
