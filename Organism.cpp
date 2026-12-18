#include "Organism.h"

#include <cmath>

Organism::Organism(sf::Vector2f position, float orientation)
	: position(position), orientation(orientation), alive(true) {
}

void Organism::update(float, World&) {
}

void Organism::addCell(std::unique_ptr<Cell> cell) {
	if (!cell) {
		return;
	}
	cells.push_back(std::move(cell));
	syncCellPositions();
}

void Organism::setPosition(sf::Vector2f newPosition) {
	position = newPosition;
	syncCellPositions();
}

void Organism::setOrientation(float newOrientation) {
	orientation = newOrientation;
	syncCellPositions();
}

sf::Vector2f Organism::getCenterOfMass() const {
	if (cells.empty()) {
		return position;
	}

	sf::Vector2f center(0.0f, 0.0f);
	for (const auto& cell : cells) {
		center += cell->getPosition();
	}
	return center / static_cast<float>(cells.size());
}

void Organism::syncCellPositions() {
	const float c = std::cos(orientation);
	const float s = std::sin(orientation);
	for (const auto& cell : cells) {
		const sf::Vector2f offset = cell->getLocalOffset();
		cell->setPosition(position + sf::Vector2f(
			offset.x * c - offset.y * s,
			offset.x * s + offset.y * c));
	}
}

float Organism::getTotalEnergy() const {
	float total = 0.0f;
	for (const auto& cell : cells) {
		total += cell->getEnergy();
	}
	return total;
}
