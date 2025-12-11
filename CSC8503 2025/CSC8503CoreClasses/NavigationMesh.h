#pragma once
#include "NavigationMap.h"
#include "Plane.h"
#include <string>
#include <vector>
#include <map>

namespace NCL {
	namespace CSC8503 {
		// Forward declare NavTri so it can be used in public methods
		struct NavTri {
			Plane   triPlane;
			Vector3 centroid;
			float	area;
			NavTri* neighbours[3];

			int indices[3];

			NavTri() {
				area = 0.0f;
				neighbours[0] = nullptr;
				neighbours[1] = nullptr;
				neighbours[2] = nullptr;

				indices[0] = -1;
				indices[1] = -1;
				indices[2] = -1;
			}
		};

		class NavigationMesh : public NavigationMap {
		public:
			NavigationMesh();
			NavigationMesh(const std::string& filename);
			~NavigationMesh();

			bool FindPath(const Vector3& from, const Vector3& to, NavigationPath& outPath) override;

			// Visualization methods
			void DrawNavMesh(bool drawTriangles = true, bool drawConnections = true);
			void SetVisualizationEnabled(bool enabled) { visualizationEnabled = enabled; }
			bool IsVisualizationEnabled() const { return visualizationEnabled; }

			// NEW: Getter for triangles (needed for random spawning)
			const std::vector<NavTri>& GetAllTris() const { return allTris; }

		protected:
			const NavTri* GetTriForPosition(const Vector3& pos) const;

			std::vector<NavTri>		allTris;
			std::vector<Vector3>	allVerts;

			// Visualization state
			bool visualizationEnabled = false;
		};
	}
}