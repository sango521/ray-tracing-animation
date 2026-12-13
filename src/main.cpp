#include <SFML/Graphics.hpp>
#include <vector>
#include <algorithm>
#include <optional>
#include <cmath>

const float PI = 3.14159265f;

struct Intersect
{
	bool result;
	sf::Vector2f pos;
};

Intersect lineIntersect(
		sf::Vector2f &A,
		sf::Vector2f &B,
		sf::Vector2f &C,
		sf::Vector2f &D)
{
	const sf::Vector2f r = B - A;
	const sf::Vector2f s = D - C;
	const float crossRS = r.x * s.y - r.y * s.x;
	const sf::Vector2f cMinusA = C - A;

	if (crossRS == 0.f)
	{
		return {false, sf::Vector2f{0.f, 0.f}};
	}

	const float t = (cMinusA.x * s.y - cMinusA.y * s.x) / crossRS;
	const float u = (cMinusA.x * r.y - cMinusA.y * r.x) / crossRS;

	if (t >= 0.f && t <= 1.f && u >= 0.f && u <= 1.f)
	{
		return {true, A + r * t};
	}

	return {false, sf::Vector2f{0.f, 0.f}};
};

int main()
{
	// WINDOW CONFIG
	const float windowWidth = 800.f;
	const float windowHeight = 500.f;

	sf::RenderWindow window(
			sf::VideoMode({static_cast<unsigned int>(windowWidth),
										 static_cast<unsigned int>(windowHeight)}),
			"2D Ray Tracing");
	window.setFramerateLimit(60);

	// CURSOR
	sf::CircleShape cursor(2.f);
	cursor.setOrigin({cursor.getRadius(),
										cursor.getRadius()});

	// POLYGONS
	std::vector<sf::VertexArray> polygons;

	// Polygon 0 - window bounding box
	sf::VertexArray polygon0(sf::PrimitiveType::LineStrip);
	polygon0.append(sf::Vertex{{0.f, 0.f}, sf::Color::Black});
	polygon0.append(sf::Vertex{{windowWidth, 0.f}, sf::Color::Black});
	polygon0.append(sf::Vertex{{windowWidth, windowHeight}, sf::Color::Black});
	polygon0.append(sf::Vertex{{0.f, windowHeight}, sf::Color::Black});
	polygon0.append(polygon0[0]); // Close polygon
	polygons.push_back(polygon0);

	// Polygon 1
	sf::VertexArray polygon1(sf::PrimitiveType::LineStrip);
	polygon1.append(sf::Vertex{{180.f, 90.f}, sf::Color::Black});
	polygon1.append(sf::Vertex{{260.f, 70.f}, sf::Color::Black});
	polygon1.append(sf::Vertex{{300.f, 150.f}, sf::Color::Black});
	polygon1.append(sf::Vertex{{250.f, 220.f}, sf::Color::Black});
	polygon1.append(sf::Vertex{{160.f, 190.f}, sf::Color::Black});
	polygon1.append(polygon1[0]); // Close polygon
	polygons.push_back(polygon1);

	// Polygon 2
	sf::VertexArray polygon2(sf::PrimitiveType::LineStrip);
	polygon2.append(sf::Vertex{{480.f, 80.f}, sf::Color::Black});
	polygon2.append(sf::Vertex{{610.f, 110.f}, sf::Color::Black});
	polygon2.append(sf::Vertex{{590.f, 180.f}, sf::Color::Black});
	polygon2.append(sf::Vertex{{510.f, 210.f}, sf::Color::Black});
	polygon2.append(sf::Vertex{{440.f, 170.f}, sf::Color::Black});
	polygon2.append(polygon2[0]); // Close polygon
	polygons.push_back(polygon2);

	// Polygon 3
	sf::VertexArray polygon3(sf::PrimitiveType::LineStrip);
	polygon3.append(sf::Vertex{{350.f, 320.f}, sf::Color::Black});
	polygon3.append(sf::Vertex{{430.f, 280.f}, sf::Color::Black});
	polygon3.append(sf::Vertex{{470.f, 410.f}, sf::Color::Black});
	polygon3.append(polygon3[0]); // Close polygon
	polygons.push_back(polygon3);

	// Polygon 4
	sf::VertexArray polygon4(sf::PrimitiveType::LineStrip);
	polygon4.append(sf::Vertex{{90.f, 350.f}, sf::Color::Black});
	polygon4.append(sf::Vertex{{190.f, 300.f}, sf::Color::Black});
	polygon4.append(sf::Vertex{{150.f, 430.f}, sf::Color::Black});
	polygon4.append(polygon4[0]); // Close polygon
	polygons.push_back(polygon4);

	// Polygon 5
	sf::VertexArray polygon5(sf::PrimitiveType::LineStrip);
	polygon5.append(sf::Vertex{{590.f, 340.f}, sf::Color::Black});
	polygon5.append(sf::Vertex{{720.f, 300.f}, sf::Color::Black});
	polygon5.append(sf::Vertex{{650.f, 440.f}, sf::Color::Black});
	polygon5.append(polygon5[0]); // Close polygon
	polygons.push_back(polygon5);

	// MAIN WINDOW LOOP
	while (window.isOpen())
	{

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}
			else if (const auto *moved = event->getIf<sf::Event::MouseMoved>())
			{
				// follow mouse position
				cursor.setPosition(
						window.mapPixelToCoords(moved->position));
			}
		}

		// RAY GENERATION
		std::vector<sf::VertexArray> rays;

		const float length = 1000.f;

		for (int angle = 0; angle < 360; angle += 40)
		{
			sf::VertexArray ray(sf::PrimitiveType::Lines);

			ray.append(sf::Vertex{cursor.getPosition(), sf::Color::Black});
			ray.append(sf::Vertex{
					{cursor.getPosition().x + length * std::cos(angle * PI / 180.f),
					 cursor.getPosition().y + length * std::sin(angle * PI / 180.f)},
					sf::Color::Black});

			rays.push_back(ray);
		}

		// COLLISIONS
		for (auto &ray : rays)
		{
			std::vector<Intersect> collisions;

			sf::Vector2f &rayStart = ray[0].position;
			sf::Vector2f &rayEnd = ray[1].position;

			for (auto &polygon : polygons)
			{
				// The polygon has a repeated closing vertex, so stop before that one
				for (std::size_t i = 0; i + 1 < polygon.getVertexCount(); ++i)
				{
					sf::Vector2f edgeStart = polygon[i].position;
					sf::Vector2f edgeEnd = polygon[i + 1].position;

					Intersect intersection =
							lineIntersect(rayStart, rayEnd, edgeStart, edgeEnd);

					if (intersection.result)
					{
						collisions.push_back(intersection);
					}
				}
			}

			// take the shortest
			const auto closest = std::min_element(
					collisions.begin(),
					collisions.end(),
					[rayStart](const Intersect &a, const Intersect &b)
					{
						const float distanceA =
								std::pow(a.pos.x - rayStart.x, 2) +
								std::pow(a.pos.y - rayStart.y, 2);

						const float distanceB =
								std::pow(b.pos.x - rayStart.x, 2) +
								std::pow(b.pos.y - rayStart.y, 2);

						return distanceA < distanceB;
					});

			if (closest != collisions.end())
			{
				sf::Vector2f closestPoint = closest->pos;

				// update ray visibility
				rayEnd = closestPoint;
			}
		}

		// RENDERING
		window.clear(sf::Color::White);

		for (size_t i = 1; i < polygons.size(); ++i)
		{
			window.draw(polygons[i]);
		}

		for (size_t i = 0; i < rays.size(); ++i)
		{
			window.draw(rays[i]);
			
			// fill visibility polygons (triangles)
			sf::ConvexShape rayTriangle;

			rayTriangle.setPointCount(3);
			rayTriangle.setPoint(0, rays[i][0].position);
			rayTriangle.setPoint(1, rays[i][1].position);

			if (i == rays.size() - 1){
				rayTriangle.setPoint(2, rays[0][1].position);
			} else {
				rayTriangle.setPoint(2, rays[i+1][1].position);
			}
			

			rayTriangle.setFillColor(sf::Color::Red);

			window.draw(rayTriangle);
		}

		window.draw(cursor);

		window.display();
	}
}
