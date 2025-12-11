#include "NavigationMesh.h"
#include "Assets.h"
#include "Maths.h"
#include <fstream>
#include <algorithm>
using namespace NCL;
using namespace CSC8503;
using namespace std;

NavigationMesh::NavigationMesh()
{
}

NavigationMesh::NavigationMesh(const std::string& filename)
{
	ifstream file(Assets::DATADIR + filename);

	int numVertices = 0;
	int numIndices = 0;

	file >> numVertices;
	file >> numIndices;

	for (int i = 0; i < numVertices; ++i) {
		Vector3 vert;
		file >> vert.x;
		file >> vert.y;
		file >> vert.z;

		allVerts.emplace_back(vert);
	}

	allTris.resize(numIndices / 3);

	for (int i = 0; i < allTris.size(); ++i) {
		NavTri* tri = &allTris[i];
		file >> tri->indices[0];
		file >> tri->indices[1];
		file >> tri->indices[2];

		tri->centroid = allVerts[tri->indices[0]] +
			allVerts[tri->indices[1]] +
			allVerts[tri->indices[2]];

		tri->centroid = allTris[i].centroid / 3.0f;

		tri->triPlane = Plane::PlaneFromTri(allVerts[tri->indices[0]],
			allVerts[tri->indices[1]],
			allVerts[tri->indices[2]]);

		tri->area = Maths::AreaofTri3D(allVerts[tri->indices[0]], allVerts[tri->indices[1]], allVerts[tri->indices[2]]);
	}
	for (int i = 0; i < allTris.size(); ++i) {
		NavTri* tri = &allTris[i];
		for (int j = 0; j < 3; ++j) {
			int index = 0;
			file >> index;
			if (index != -1) {
				tri->neighbours[j] = &allTris[index];
			}
		}
	}
}

NavigationMesh::~NavigationMesh()
{
}

bool NavigationMesh::FindPath(const Vector3& from, const Vector3& to, NavigationPath& outPath) {
	bool PathDebugText = false;

	if (PathDebugText) {
		std::cout << "\n=== NavMesh FindPath ===" << std::endl;
		std::cout << "From (world): (" << from.x << ", " << from.y << ", " << from.z << ")" << std::endl;
		std::cout << "To (world): (" << to.x << ", " << to.y << ", " << to.z << ")" << std::endl;
	}

	const NavTri* start = GetTriForPosition(from);
	const NavTri* end = GetTriForPosition(to);

	if (!start) {
		if (PathDebugText) {
			std::cout << "ERROR: Start position NOT on NavMesh!" << std::endl;
			std::cout << "Start XZ: (" << from.x << ", " << from.z << ")" << std::endl;
		}

		// Show NavMesh bounds
		if (!allTris.empty()) {
			float minX = FLT_MAX, maxX = -FLT_MAX;
			float minZ = FLT_MAX, maxZ = -FLT_MAX;
			for (const NavTri& t : allTris) {
				minX = std::min(minX, t.centroid.x);
				maxX = std::max(maxX, t.centroid.x);
				minZ = std::min(minZ, t.centroid.z);
				maxZ = std::max(maxZ, t.centroid.z);
			}
			if (PathDebugText) {
				std::cout << "NavMesh bounds: X[" << minX << " to " << maxX
					<< "] Z[" << minZ << " to " << maxZ << "]" << std::endl;
			}
		}
		return false;
	}

	if (!end) {
		if (PathDebugText) {
			std::cout << "ERROR: End position NOT on NavMesh!" << std::endl;
			std::cout << "End XZ: (" << to.x << ", " << to.z << ")" << std::endl;
		}
		return false;
	}

	if (start == end) {
		outPath.PushWaypoint(to);
		return true;
	}

	// A* pathfinding
	std::vector<const NavTri*> openList;
	std::vector<const NavTri*> closedList;
	std::map<const NavTri*, float> gScores;
	std::map<const NavTri*, float> fScores;
	std::map<const NavTri*, const NavTri*> cameFrom;

	openList.push_back(start);
	gScores[start] = 0.0f;
	fScores[start] = Vector::Length(end->centroid - start->centroid);

	while (!openList.empty()) {
		const NavTri* current = openList[0];
		float lowestF = fScores[current];

		for (const NavTri* tri : openList) {
			if (fScores[tri] < lowestF) {
				current = tri;
				lowestF = fScores[tri];
			}
		}

		if (current == end) {
			// Reconstruct path
			std::vector<Vector3> path;
			const NavTri* node = end;

			while (node != nullptr) {
				path.push_back(node->centroid);
				node = (cameFrom.find(node) != cameFrom.end()) ? cameFrom[node] : nullptr;
			}

			for (int i = path.size() - 1; i >= 0; --i) {
				outPath.PushWaypoint(path[i]);
			}

			if (PathDebugText) {
				std::cout << "Path found with " << path.size() << " waypoints!" << std::endl;
			}
			return true;
		}

		openList.erase(std::remove(openList.begin(), openList.end(), current), openList.end());
		closedList.push_back(current);

		for (int i = 0; i < 3; ++i) {
			const NavTri* neighbour = current->neighbours[i];

			if (!neighbour) continue;

			if (std::find(closedList.begin(), closedList.end(), neighbour) != closedList.end()) {
				continue;
			}

			float tentativeG = gScores[current] + Vector::Length(neighbour->centroid - current->centroid);

			bool inOpen = std::find(openList.begin(), openList.end(), neighbour) != openList.end();

			if (!inOpen) {
				openList.push_back(neighbour);
			}
			else if (tentativeG >= gScores[neighbour]) {
				continue;
			}

			cameFrom[neighbour] = current;
			gScores[neighbour] = tentativeG;
			fScores[neighbour] = tentativeG + Vector::Length(end->centroid - neighbour->centroid);
		}
	}

	if (PathDebugText) {
		std::cout << "NavMesh: No path found!" << std::endl;
	}
	return false;
}

const NavigationMesh::NavTri* NavigationMesh::GetTriForPosition(const Vector3& pos) const {
	// Project to NavMesh height
	Vector3 queryPos = pos;
	queryPos.y = 0.05f;

	// First pass: Look for exact triangle match
	for (const NavTri& t : allTris) {
		Vector3 planePoint = t.triPlane.ProjectPointOntoPlane(queryPos);

		float ta = Maths::AreaofTri3D(allVerts[t.indices[0]], allVerts[t.indices[1]], planePoint);
		float tb = Maths::AreaofTri3D(allVerts[t.indices[1]], allVerts[t.indices[2]], planePoint);
		float tc = Maths::AreaofTri3D(allVerts[t.indices[2]], allVerts[t.indices[0]], planePoint);

		float areaSum = ta + tb + tc;

		if (abs(areaSum - t.area) < 0.5f) {  // Increased tolerance
			return &t;
		}
	}

	// Second pass: Find closest triangle (2D distance, ignore Y)
	float minDist = FLT_MAX;
	const NavTri* closest = nullptr;

	for (const NavTri& t : allTris) {
		Vector3 diff = queryPos - t.centroid;
		diff.y = 0;  // Only compare XZ
		float dist = Vector::Length(diff);

		if (dist < minDist) {
			minDist = dist;
			closest = &t;
		}
	}

	if (closest && minDist < 20.0f) {  // More forgiving tolerance
		// std::cout << "Using closest triangle at 2D distance: " << minDist << std::endl;
		return closest;
	}

	std::cout << "ERROR: No suitable triangle found!" << std::endl;
	if (closest) {
		std::cout << "Closest was " << minDist << " units away (limit: 20)" << std::endl;
	}
	return nullptr;
}