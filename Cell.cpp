#include "Cell.h"

Cell::Cell(sf::Vector2f localOffset, float radius, sf::Color color)
	: localOffset(localOffset), position(localOffset), radius(radius), color(color), energy(0.0f), alive(true) {
}
