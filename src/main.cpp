#include <SFML/Graphics.hpp>
#include <vector>
#include <algorithm>
#include <optional>
#include <cmath>

const float PI = 3.14159265f;

// HELPER STRUCTS & FUNCTIONS
struct IntersectPoint
{
	std::optional<sf::Vector2f> pos;
	std::optional<sf::Angle> angle;
};

IntersectPoint lineIntersect(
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
		return {std::nullopt, std::nullopt};
	}

	const float t = (cMinusA.x * s.y - cMinusA.y * s.x) / crossRS;
	const float u = (cMinusA.x * r.y - cMinusA.y * r.x) / crossRS;

	if (t >= 0.f && t <= 1.f && u >= 0.f && u <= 1.f)
	{
		return {A + r * t, sf::radians(atan2f(r.y, r.x))};
	}

	return {std::nullopt, std::nullopt};
};

float getAngle(const sf::Vector2f &cursorPoint, const sf::Vector2f &vertexPoint)
{
	sf::Vector2f dir = vertexPoint - cursorPoint;

	return atan2f(dir.y, dir.x);
}

class LightSource
{
private:
	size_t m_numberOfLights;
	float m_radialDistance;
	std::vector<sf::CircleShape> m_lightSources;

public:
	// init with the origin light source
	explicit LightSource(const size_t n, const float radius)
			: m_numberOfLights{n}, m_radialDistance{radius}
	{
		// init - central light source
		sf::CircleShape originLightSource(2.f);
		originLightSource.setOrigin({originLightSource.getRadius(),
																 originLightSource.getRadius()});
		originLightSource.setFillColor(sf::Color::Red);
		m_lightSources.push_back(originLightSource);

		// init - circle of light point around the origin
		for (size_t n = 1; n <= m_numberOfLights; n++)
		{
			sf::CircleShape newLightSource(2.f);
			newLightSource.setOrigin({newLightSource.getRadius(),
																newLightSource.getRadius()});
			newLightSource.setFillColor(sf::Color::Red);

			m_lightSources.push_back(newLightSource);
		}
	}

	void updatePositions(const sf::Vector2f newPos)
	{
		// update - central light source
		m_lightSources[0].setPosition(newPos);

		for (size_t i = 1; i < m_lightSources.size(); i++)
		{
			float angle = (i - 1) * (360.f / m_numberOfLights);

			m_lightSources[i].setPosition(
					sf::Vector2f{
							newPos.x + m_radialDistance * cosf(angle * (PI / 180.f)),
							newPos.y + m_radialDistance * sinf(angle * (PI / 180.f))});
		}
	}

	std::vector<sf::CircleShape> getLightSources() { return m_lightSources; }
};

int main()
{
	// WINDOW CONFIG
	const float windowWidth = 800.f;
	const float windowHeight = 500.f;
	const int radialLightSources = 5;
	const auto alpha = static_cast<std::uint8_t>(std::lround(255.f / static_cast<float>(radialLightSources + 1)));
	const sf::Color visibilityColor{255, 255, 255, alpha};	

	sf::RenderWindow window(
			sf::VideoMode({static_cast<unsigned int>(windowWidth),
										 static_cast<unsigned int>(windowHeight)}),
			"2D Ray Tracing");
	window.setFramerateLimit(60);

	// LIGHT SOURCES
	LightSource centralLight(radialLightSources, 10.f);

	// POLYGONS
	std::vector<sf::VertexArray> polygons;

	// Polygon 0 - window bounding box
	sf::VertexArray polygon0(sf::PrimitiveType::LineStrip);
	polygon0.append(sf::Vertex{{0.f, 0.f}, sf::Color::White});
	polygon0.append(sf::Vertex{{windowWidth, 0.f}, sf::Color::White});
	polygon0.append(sf::Vertex{{windowWidth, windowHeight}, sf::Color::White});
	polygon0.append(sf::Vertex{{0.f, windowHeight}, sf::Color::White});
	polygon0.append(polygon0[0]); // Close polygon
	polygons.push_back(polygon0);

	// Polygon 1
	sf::VertexArray polygon1(sf::PrimitiveType::LineStrip);
	polygon1.append(sf::Vertex{{180.f, 90.f}, sf::Color::White});
	polygon1.append(sf::Vertex{{260.f, 70.f}, sf::Color::White});
	polygon1.append(sf::Vertex{{300.f, 150.f}, sf::Color::White});
	polygon1.append(sf::Vertex{{250.f, 220.f}, sf::Color::White});
	polygon1.append(sf::Vertex{{160.f, 190.f}, sf::Color::White});
	polygon1.append(polygon1[0]); // Close polygon
	polygons.push_back(polygon1);

	// Polygon 2
	sf::VertexArray polygon2(sf::PrimitiveType::LineStrip);
	polygon2.append(sf::Vertex{{480.f, 80.f}, sf::Color::White});
	polygon2.append(sf::Vertex{{610.f, 110.f}, sf::Color::White});
	polygon2.append(sf::Vertex{{590.f, 180.f}, sf::Color::White});
	polygon2.append(sf::Vertex{{510.f, 210.f}, sf::Color::White});
	polygon2.append(sf::Vertex{{440.f, 170.f}, sf::Color::White});
	polygon2.append(polygon2[0]); // Close polygon
	polygons.push_back(polygon2);

	// Polygon 3
	sf::VertexArray polygon3(sf::PrimitiveType::LineStrip);
	polygon3.append(sf::Vertex{{350.f, 320.f}, sf::Color::White});
	polygon3.append(sf::Vertex{{430.f, 280.f}, sf::Color::White});
	polygon3.append(sf::Vertex{{470.f, 410.f}, sf::Color::White});
	polygon3.append(polygon3[0]); // Close polygon
	polygons.push_back(polygon3);

	// Polygon 4
	sf::VertexArray polygon4(sf::PrimitiveType::LineStrip);
	polygon4.append(sf::Vertex{{90.f, 350.f}, sf::Color::White});
	polygon4.append(sf::Vertex{{190.f, 300.f}, sf::Color::White});
	polygon4.append(sf::Vertex{{150.f, 430.f}, sf::Color::White});
	polygon4.append(polygon4[0]); // Close polygon
	polygons.push_back(polygon4);

	// Polygon 5
	sf::VertexArray polygon5(sf::PrimitiveType::LineStrip);
	polygon5.append(sf::Vertex{{590.f, 340.f}, sf::Color::White});
	polygon5.append(sf::Vertex{{720.f, 300.f}, sf::Color::White});
	polygon5.append(sf::Vertex{{650.f, 440.f}, sf::Color::White});
	polygon5.append(polygon5[0]); // Close polygon
	polygons.push_back(polygon5);

	// MAIN WINDOW LOOP
	while (window.isOpen())
	{

		// EVENTS LOOP
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}
			else if (const auto *moved = event->getIf<sf::Event::MouseMoved>())
			{
				// update light sources positions here
				centralLight.updatePositions(window.mapPixelToCoords(moved->position));
			}
		}

		// visibility polygons vector
		std::vector<sf::VertexArray> visibilityPolygons;

		for (auto &lightSource : centralLight.getLightSources())
		{
			// RAY CASTING
			std::vector<sf::VertexArray> rays;

			for (auto &polygon : polygons)
			{
				for (auto &vertex : polygon)
				{
					// main ray
					sf::VertexArray ray(sf::PrimitiveType::Lines);

					// offset rays
					sf::VertexArray rayPrev(sf::PrimitiveType::Lines);
					sf::VertexArray rayNext(sf::PrimitiveType::Lines);

					// start - lightSource point
					ray.append(sf::Vertex{lightSource.getPosition(), sf::Color::White});
					rayPrev.append(sf::Vertex{lightSource.getPosition(), sf::Color::White});
					rayNext.append(sf::Vertex{lightSource.getPosition(), sf::Color::White});

					// end - polygon vertices
					ray.append(sf::Vertex{vertex.position, sf::Color::White});

					float baseAngle = getAngle(lightSource.getPosition(), vertex.position);

					rayPrev.append(sf::Vertex{{lightSource.getPosition().x + 1000.f * cosf(baseAngle - 0.001f),
																		lightSource.getPosition().y + 1000.f * sinf(baseAngle - 0.001f)},
																		sf::Color::White});

					rayNext.append(sf::Vertex{{lightSource.getPosition().x + 1000.f * cosf(baseAngle + 0.001f),
																		lightSource.getPosition().y + 1000.f * sinf(baseAngle + 0.001f)},
																		sf::Color::White});

					rays.push_back(ray);
					rays.push_back(rayPrev);
					rays.push_back(rayNext);
				}
			}

			// COLLISIONS
			std::vector<IntersectPoint> visibilityPoints;

			// compute the closest collision point for every ray
			for (auto &ray : rays)
			{
				std::vector<IntersectPoint> rayCollisions;

				sf::Vector2f &rayStart = ray[0].position;
				sf::Vector2f &rayEnd = ray[1].position;

				for (auto &polygon : polygons)
				{
					// the polygon has a repeated closing vertex, so stop before that one
					for (std::size_t i = 0; i + 1 < polygon.getVertexCount(); ++i)
					{
						sf::Vector2f edgeStart = polygon[i].position;
						sf::Vector2f edgeEnd = polygon[i + 1].position;

						IntersectPoint intersection =
								lineIntersect(rayStart, rayEnd, edgeStart, edgeEnd);

						if (intersection.pos.has_value())
						{
							rayCollisions.push_back(intersection);
						}
					}
				}

				// take the shortest
				const auto closest = std::min_element(
						rayCollisions.begin(),
						rayCollisions.end(),
						[rayStart](const IntersectPoint &a, const IntersectPoint &b)
						{
							const float distanceA =
									std::pow(a.pos.value().x - rayStart.x, 2) +
									std::pow(a.pos.value().y - rayStart.y, 2);

							const float distanceB =
									std::pow(b.pos.value().x - rayStart.x, 2) +
									std::pow(b.pos.value().y - rayStart.y, 2);

							return distanceA < distanceB;
						});

				if (closest != rayCollisions.end())
				{
					// update ray visibility
					rayEnd = closest->pos.value();

					// add the point to the visible ones
					visibilityPoints.push_back(*closest);
				}
			}

			std::sort(
					visibilityPoints.begin(),
					visibilityPoints.end(),
					[](const IntersectPoint &a, const IntersectPoint &b)
					{
						return a.angle.value() < b.angle.value();
					});

			// build the triangle fan from the central point
			sf::VertexArray visibilityPolygon(sf::PrimitiveType::TriangleFan);
			visibilityPolygon.append(sf::Vertex{lightSource.getPosition(), visibilityColor});

			for (auto &point : visibilityPoints)
			{
				visibilityPolygon.append(sf::Vertex{point.pos.value(), visibilityColor});
			}
			visibilityPolygon.append(sf::Vertex{visibilityPoints[0].pos.value(), visibilityColor});

			visibilityPolygons.push_back(visibilityPolygon);
		}

		// RENDERING
		window.clear(sf::Color::Black);

		// render - static polygons
		for (size_t i = 1; i < polygons.size(); ++i)
		{
			window.draw(polygons[i]);
		}

		// render - visibility polygons
		const sf::RenderStates additiveStates{sf::BlendAdd};
		for(auto &visibilityPolygon: visibilityPolygons)
		{
			window.draw(visibilityPolygon, additiveStates);
		}

		// render - lightsources
		for (auto &lightSource : centralLight.getLightSources())
		{
			window.draw(lightSource);
		}

		window.display();
	}
}
