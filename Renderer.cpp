#include "Renderer.h"
#include "Simulation.h"
#include "MulticellStats.h"
#include "Utils.h"

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace {
	constexpr int CIRCLE_SEGMENTS = 12;

	void appendCircle(sf::VertexArray& array, Vec2 center, float radius, sf::Color color) {
		const sf::Vector2f sfCenter{ center.x, center.y };
		for (int i = 0; i < CIRCLE_SEGMENTS; ++i) {
			const float angle0 = 2.0f * PI * static_cast<float>(i) / CIRCLE_SEGMENTS;
			const float angle1 = 2.0f * PI * static_cast<float>(i + 1) / CIRCLE_SEGMENTS;
			const sf::Vertex vertices[3] = {
				sf::Vertex{ sfCenter, color },
				sf::Vertex{ { sfCenter.x + radius * std::cos(angle0), sfCenter.y + radius * std::sin(angle0) }, color },
				sf::Vertex{ { sfCenter.x + radius * std::cos(angle1), sfCenter.y + radius * std::sin(angle1) }, color }
			};
			for (const auto& vertex : vertices) {
				array.append(vertex);
			}
		}
	}

	constexpr int CONE_SEGMENTS = 16;

	void appendCone(sf::VertexArray& array, Vec2 center, float heading,
		float fov, float range, sf::Color color) {
		const float angle = std::clamp(fov, 0.0f, 2.0f * PI);
		const float halfAngle = angle * 0.5f;
		const sf::Vector2f sfCenter{ center.x, center.y };
		for (int i = 0; i < CONE_SEGMENTS; ++i) {
			const float angle0 = heading - halfAngle + angle * static_cast<float>(i) / CONE_SEGMENTS;
			const float angle1 = heading - halfAngle + angle * static_cast<float>(i + 1) / CONE_SEGMENTS;
			const sf::Vertex vertices[3] = {
				sf::Vertex{ sfCenter, color },
				sf::Vertex{ { sfCenter.x + range * std::cos(angle0), sfCenter.y + range * std::sin(angle0) }, color },
				sf::Vertex{ { sfCenter.x + range * std::cos(angle1), sfCenter.y + range * std::sin(angle1) }, color }
			};
			for (const auto& vertex : vertices) {
				array.append(vertex);
			}
		}
	}

	// The world is toroidal and sensing uses toroidalDelta, so a cone near an
	// edge must also be drawn on the opposite side to match what is detected.
	void appendWrappedCone(sf::VertexArray& array, Vec2 center, float heading,
		float fov, float range, sf::Color color, float width, float height) {
		std::vector<float> offsetsX{ 0.0f };
		std::vector<float> offsetsY{ 0.0f };
		if (center.x < range) {
			offsetsX.push_back(width);
		}
		if (center.x > width - range) {
			offsetsX.push_back(-width);
		}
		if (center.y < range) {
			offsetsY.push_back(height);
		}
		if (center.y > height - range) {
			offsetsY.push_back(-height);
		}
		for (const float dx : offsetsX) {
			for (const float dy : offsetsY) {
				appendCone(array, Vec2(center.x + dx, center.y + dy), heading, fov, range, color);
			}
		}
	}
}

Renderer::Renderer(sf::RenderWindow& window, Simulation& simulation)
	: window(window), simulation(simulation), text(font) {
	fontLoaded = font.openFromFile("C:/Windows/Fonts/arial.ttf");
	text.setCharacterSize(16);
	text.setFillColor(sf::Color::White);
	text.setPosition({ 10.f, 10.f });

	organismCenters.setPrimitiveType(sf::PrimitiveType::Triangles);
	cells.setPrimitiveType(sf::PrimitiveType::Triangles);
	foods.setPrimitiveType(sf::PrimitiveType::Triangles);
	visionCones.setPrimitiveType(sf::PrimitiveType::Triangles);
}

void Renderer::render() {
	window.clear(sf::Color(12, 16, 24));

	organismCenters.clear();
	cells.clear();
	foods.clear();
	visionCones.clear();

	for (const auto& food : simulation.getWorld().getFoods()) {
		if (food && food->isAlive()) {
			appendCircle(foods, food->getPosition(), food->getRadius(),
				sf::Color(255, 220, 80, 180));
		}
	}

	for (const auto& organism : simulation.getWorld().getOrganisms()) {
		if (!organism->isAlive()) {
			continue;
		}
		appendCircle(organismCenters, organism->getPosition(), 5.0f,
			sf::Color(255, 255, 255, 70));
		for (const auto& cell : organism->getCells()) {
			if (cell->isAlive()) {
				const CellTraits& traits = cell->getTraits();
				if (traits.sensorPct > 1.0f) {
					appendWrappedCone(visionCones, cell->getPosition(), cell->getHeading(),
						traits.FOV, traits.senseRange, sf::Color(90, 170, 255, 45),
						simulation.getWorld().getWidth(), simulation.getWorld().getHeight());
				}
				appendCircle(cells, cell->getPosition(), cell->getRadius(),
					sf::Color(120, 220, 120));
			}
		}
	}

	window.draw(visionCones);
	window.draw(foods);
	window.draw(organismCenters);
	window.draw(cells);

	updateStats();
	window.display();
}

void Renderer::updateStats() {
	if (!fontLoaded) {
		return;
	}
	const MulticellStats stats = simulation.getStats();
	text.setString("Organisms: " + std::to_string(stats.organismCount) +
		"\nCells: " + std::to_string(stats.totalCellCount) +
		"\nMulticellular: " + std::to_string(stats.multicellularCount) +
		"\nFPS: " + std::to_string(FPS()));
	window.draw(text);
}

float Renderer::FPS() {
	static sf::Clock clock;
	return 1.0f / clock.restart().asSeconds();
}
