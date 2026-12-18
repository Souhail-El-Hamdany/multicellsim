#include "Renderer.h"
#include "Simulation.h"
#include "MulticellStats.h"

#include <SFML/Graphics.hpp>
#include <cmath>
#include <string>

namespace {
	constexpr int CIRCLE_SEGMENTS = 12;
	constexpr float TWO_PI = 6.28318530717958647692f;

	void appendCircle(sf::VertexArray& array, sf::Vector2f center, float radius, sf::Color color) {
		for (int i = 0; i < CIRCLE_SEGMENTS; ++i) {
			const float angle0 = TWO_PI * static_cast<float>(i) / CIRCLE_SEGMENTS;
			const float angle1 = TWO_PI * static_cast<float>(i + 1) / CIRCLE_SEGMENTS;
			const sf::Vertex vertices[3] = {
				sf::Vertex{ center, color },
				sf::Vertex{ { center.x + radius * std::cos(angle0), center.y + radius * std::sin(angle0) }, color },
				sf::Vertex{ { center.x + radius * std::cos(angle1), center.y + radius * std::sin(angle1) }, color }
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
}

void Renderer::render() {
	window.clear(sf::Color(12, 16, 24));

	organismCenters.clear();
	cells.clear();

	for (const auto& organism : simulation.getWorld().getOrganisms()) {
		if (!organism->isAlive()) {
			continue;
		}
		appendCircle(organismCenters, organism->getPosition(), 5.0f,
			sf::Color(255, 255, 255, 70));
		for (const auto& cell : organism->getCells()) {
			if (cell->isAlive()) {
				appendCircle(cells, cell->getPosition(), cell->getRadius(), cell->getColor());
			}
		}
	}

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
