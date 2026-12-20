#include "Renderer.h"
#include "Simulation.h"
#include "MulticellStats.h"
#include "Utils.h"

#include <SFML/Graphics.hpp>
#include <cmath>
#include <string>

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
}

void Renderer::render() {
	window.clear(sf::Color(12, 16, 24));

	organismCenters.clear();
	cells.clear();
	foods.clear();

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
				appendCircle(cells, cell->getPosition(), cell->getRadius(),
					sf::Color(120, 220, 120));
			}
		}
	}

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
