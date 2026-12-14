#include "PathFinder.h"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <utility>

std::vector<CellPosition> PathFinder::findPath(
	const CellPosition& start, const CellPosition& goal, const Field& field,
	const std::set<CellPosition>& blocked) const {
	if (!field.isInside(start) || !field.isPassable(goal)) {
		return {};
	}
	if (start == goal) {
		return {start};
	}

	constexpr int kRowOffsets[4] = {-1, 1, 0, 0};
	constexpr int kColOffsets[4] = {0, 0, -1, 1};
	constexpr int kUnreached = std::numeric_limits<int>::max();
	const CellPosition kNoParent{-1, -1};

	std::vector<std::vector<int>> distance(
		field.height(), std::vector<int>(field.width(), kUnreached));
	std::vector<std::vector<CellPosition>> parent(
		field.height(), std::vector<CellPosition>(field.width(), kNoParent));

	using Node = std::pair<int, CellPosition>;
	std::priority_queue<Node, std::vector<Node>, std::greater<Node>> queue;
	distance[start.row][start.col] = 0;
	queue.push({0, start});

	while (!queue.empty()) {
		const Node node = queue.top();
		queue.pop();
		const int cost = node.first;
		const CellPosition current = node.second;
		if (cost != distance[current.row][current.col]) {
			continue;
		}
		if (current == goal) {
			break;
		}
		for (int i = 0; i < 4; ++i) {
			const CellPosition neighbor{current.row + kRowOffsets[i],
										current.col + kColOffsets[i]};
			if (!field.isPassable(neighbor)) {
				continue;
			}
			if (neighbor != goal && blocked.count(neighbor) > 0) {
				continue;
			}
			const int next_cost = cost + field.difficulty(neighbor);
			if (next_cost < distance[neighbor.row][neighbor.col]) {
				distance[neighbor.row][neighbor.col] = next_cost;
				parent[neighbor.row][neighbor.col] = current;
				queue.push({next_cost, neighbor});
			}
		}
	}

	if (distance[goal.row][goal.col] == kUnreached) {
		return {};
	}

	std::vector<CellPosition> path;
	for (CellPosition current = goal; current != start;
		 current = parent[current.row][current.col]) {
		path.push_back(current);
	}
	path.push_back(start);
	std::reverse(path.begin(), path.end());
	return path;
}

int PathFinder::pathCost(const std::vector<CellPosition>& path,
						 const Field& field) const {
	int total = 0;
	for (std::size_t i = 1; i < path.size(); ++i) {
		total += field.difficulty(path[i]);
	}
	return total;
}

CellPosition PathFinder::farthestWithinBudget(
	const std::vector<CellPosition>& path, const Field& field,
	int budget) const {
	if (path.empty()) {
		return CellPosition{};
	}
	CellPosition farthest = path.front();
	int spent = 0;
	for (std::size_t i = 1; i < path.size(); ++i) {
		spent += field.difficulty(path[i]);
		if (spent > budget) {
			break;
		}
		farthest = path[i];
	}
	return farthest;
}
