#pragma once

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>
#include <SFML/Graphics.hpp>

namespace spatial_grid_detail {
	inline int wrapCellIndex(int value, int count) {
		int result = value % count;
		return result < 0 ? result + count : result;
	}
}

template<typename T>
class SpatialGrid {
private:
	std::vector<std::vector<T*>> cells;
	float cellSize;
	float width;
	float height;
	int gridWidth;
	int gridHeight;

public:
	SpatialGrid(float width, float height, float cellSize)
		: cellSize(cellSize), width(width), height(height) {
		gridWidth = std::max(1, static_cast<int>(width / cellSize));
		gridHeight = std::max(1, static_cast<int>(height / cellSize));
		cells.resize(gridWidth * gridHeight);
	}

	template<typename Container>
	void rebuildGrid(const Container& objects) {
		clear();
		for (const auto& object : objects) {
			if (object && object->isAlive()) {
				cells[cellIndex(object->getPosition())].push_back(object.get());
			}
		}
	}

	void clear() {
		for (auto& cell : cells) {
			cell.clear();
		}
	}

	template<typename Func>
	void forEachInRadius(sf::Vector2f position, float radius, Func&& func) const {
		forEachInRadius(position, radius,
			[](const T*) { return true; }, std::forward<Func>(func));
	}

	template<typename Pred, typename Func>
	void forEachInRadius(sf::Vector2f position, float radius, Pred accept, Func&& func) const {
		const int minCellX = static_cast<int>(std::floor((position.x - radius) / cellSize));
		const int maxCellX = static_cast<int>(std::floor((position.x + radius) / cellSize));
		const int minCellY = static_cast<int>(std::floor((position.y - radius) / cellSize));
		const int maxCellY = static_cast<int>(std::floor((position.y + radius) / cellSize));

		const int iterateX = std::min(maxCellX - minCellX + 1, gridWidth);
		const int iterateY = std::min(maxCellY - minCellY + 1, gridHeight);
		const float radiusSquared = radius * radius;

		for (int iy = 0; iy < iterateY; ++iy) {
			const int y = spatial_grid_detail::wrapCellIndex(minCellY + iy, gridHeight);
			for (int ix = 0; ix < iterateX; ++ix) {
				const int x = spatial_grid_detail::wrapCellIndex(minCellX + ix, gridWidth);
				const int index = y * gridWidth + x;
				for (T* object : cells[index]) {
					if (!object->isAlive() || !accept(object)) {
						continue;
					}
					const sf::Vector2f objectPosition = object->getPosition();
					float dx = std::fabs(objectPosition.x - position.x);
					dx = std::min(dx, width - dx);
					float dy = std::fabs(objectPosition.y - position.y);
					dy = std::min(dy, height - dy);
					if (dx * dx + dy * dy > radiusSquared) {
						continue;
					}
					func(object);
				}
			}
		}
	}

	T* nearest(sf::Vector2f position, float maxDistance) const {
		return nearest(position, maxDistance, [](const T*) { return true; });
	}

	template<typename Pred>
	T* nearest(sf::Vector2f position, float maxDistance, Pred accept) const {
		T* best = nullptr;
		float bestDistanceSquared = maxDistance * maxDistance;

		const int minCellX = static_cast<int>(std::floor((position.x - maxDistance) / cellSize));
		const int maxCellX = static_cast<int>(std::floor((position.x + maxDistance) / cellSize));
		const int minCellY = static_cast<int>(std::floor((position.y - maxDistance) / cellSize));
		const int maxCellY = static_cast<int>(std::floor((position.y + maxDistance) / cellSize));

		const int iterateX = std::min(maxCellX - minCellX + 1, gridWidth);
		const int iterateY = std::min(maxCellY - minCellY + 1, gridHeight);

		auto axisCellDistance = [](float point, float low, float high, float extent) {
			auto distanceTo = [point](float lowBound, float highBound) {
				return point < lowBound ? lowBound - point : (point > highBound ? point - highBound : 0.0f);
			};
			return std::min({ distanceTo(low - extent, high - extent),
				distanceTo(low, high),
				distanceTo(low + extent, high + extent) });
		};

		for (int iy = 0; iy < iterateY; ++iy) {
			const int y = spatial_grid_detail::wrapCellIndex(minCellY + iy, gridHeight);
			const float cellTop = static_cast<float>(y) * cellSize;
			const float cellBottom = cellTop + cellSize;
			for (int ix = 0; ix < iterateX; ++ix) {
				const int x = spatial_grid_detail::wrapCellIndex(minCellX + ix, gridWidth);
				const int index = y * gridWidth + x;

				const float cellLeft = static_cast<float>(x) * cellSize;
				const float cellRight = std::min(cellLeft + cellSize, width);
				const float distanceX = axisCellDistance(position.x, cellLeft, cellRight, width);
				const float distanceY = axisCellDistance(position.y, cellTop,
					std::min(cellBottom, height), height);
				if (distanceX * distanceX + distanceY * distanceY > bestDistanceSquared) {
					continue;
				}

				for (T* object : cells[index]) {
					if (!object->isAlive() || !accept(object)) {
						continue;
					}
					const sf::Vector2f objectPosition = object->getPosition();
					float dx = std::fabs(objectPosition.x - position.x);
					dx = std::min(dx, width - dx);
					float dy = std::fabs(objectPosition.y - position.y);
					dy = std::min(dy, height - dy);
					const float distanceSquared = dx * dx + dy * dy;
					if (distanceSquared < bestDistanceSquared) {
						bestDistanceSquared = distanceSquared;
						best = object;
					}
				}
			}
		}
		return best;
	}

private:
	int cellX(float x) const {
		return spatial_grid_detail::wrapCellIndex(static_cast<int>(std::floor(x / cellSize)), gridWidth);
	}

	int cellY(float y) const {
		return spatial_grid_detail::wrapCellIndex(static_cast<int>(std::floor(y / cellSize)), gridHeight);
	}

	int cellIndex(sf::Vector2f position) const {
		return cellY(position.y) * gridWidth + cellX(position.x);
	}
};
