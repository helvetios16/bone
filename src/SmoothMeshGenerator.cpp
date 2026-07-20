#include "SmoothMeshGenerator.h"
#include "VoxelVolume.h"
#include <unordered_map>
#include <iostream>
#include <algorithm>
#include <glm/geometric.hpp>

void SmoothMeshGenerator::generate(const VoxelVolume& volume, 
                                   std::vector<SmoothVertex>& outVertices, 
                                   std::vector<unsigned int>& outIndices,
                                   int smoothingIterations) 
{
    outVertices.clear();
    outIndices.clear();

    int W = volume.width();
    int H = volume.height();
    int D = volume.depth();

    // To merge identical vertices, we map their grid coordinates to the vertex index.
    std::unordered_map<size_t, unsigned int> vertexMap;

    auto getVertexIndex = [&](int x, int y, int z) -> unsigned int {
        size_t key = (size_t)z * (W + 1) * (H + 1) + (size_t)y * (W + 1) + (size_t)x;
        auto it = vertexMap.find(key);
        if (it != vertexMap.end()) {
            return it->second;
        }
        unsigned int idx = static_cast<unsigned int>(outVertices.size());
        vertexMap[key] = idx;
        outVertices.push_back({ glm::vec3(x, y, z), glm::vec3(0.0f) });
        return idx;
    };

    const int faces[6][4] = {
        {0, 4, 7, 3}, // -X
        {5, 1, 2, 6}, // +X
        {0, 1, 5, 4}, // -Y
        {3, 7, 6, 2}, // +Y
        {1, 0, 3, 2}, // -Z
        {4, 5, 6, 7}  // +Z
    };
    
    const int offsets[6][3] = {
        {-1, 0, 0}, {1, 0, 0}, {0, -1, 0}, {0, 1, 0}, {0, 0, -1}, {0, 0, 1}
    };

    // 1. Build the initial blocky mesh, merging vertices
    const auto& surfaceVoxels = volume.surfaceVoxels();
    for (const auto& voxel : surfaceVoxels) {
        int vx = voxel.x;
        int vy = voxel.y;
        int vz = voxel.z;

        // Corners for this voxel
        int corners[8][3] = {
            {vx, vy, vz}, {vx+1, vy, vz}, {vx+1, vy+1, vz}, {vx, vy+1, vz},
            {vx, vy, vz+1}, {vx+1, vy, vz+1}, {vx+1, vy+1, vz+1}, {vx, vy+1, vz+1}
        };

        for (int f = 0; f < 6; ++f) {
            int nx = vx + offsets[f][0];
            int ny = vy + offsets[f][1];
            int nz = vz + offsets[f][2];

            // If neighbor is empty (or out of bounds), we need to draw this face
            if (!volume.isActive(nx, ny, nz)) {
                unsigned int i0 = getVertexIndex(corners[faces[f][0]][0], corners[faces[f][0]][1], corners[faces[f][0]][2]);
                unsigned int i1 = getVertexIndex(corners[faces[f][1]][0], corners[faces[f][1]][1], corners[faces[f][1]][2]);
                unsigned int i2 = getVertexIndex(corners[faces[f][2]][0], corners[faces[f][2]][1], corners[faces[f][2]][2]);
                unsigned int i3 = getVertexIndex(corners[faces[f][3]][0], corners[faces[f][3]][1], corners[faces[f][3]][2]);

                // Triangle 1
                outIndices.push_back(i0);
                outIndices.push_back(i1);
                outIndices.push_back(i2);
                // Triangle 2
                outIndices.push_back(i0);
                outIndices.push_back(i2);
                outIndices.push_back(i3);
            }
        }
    }

    std::cout << "Initial mesh: " << outVertices.size() << " vertices, " << (outIndices.size()/3) << " triangles." << std::endl;

    // 2. Build adjacency list for Laplacian Smoothing
    if (smoothingIterations > 0 && !outVertices.empty()) {
        std::vector<std::vector<unsigned int>> adj(outVertices.size());
        for (size_t i = 0; i < outIndices.size(); i += 3) {
            unsigned int i0 = outIndices[i];
            unsigned int i1 = outIndices[i+1];
            unsigned int i2 = outIndices[i+2];

            adj[i0].push_back(i1); adj[i0].push_back(i2);
            adj[i1].push_back(i0); adj[i1].push_back(i2);
            adj[i2].push_back(i0); adj[i2].push_back(i1);
        }

        // Remove duplicates in adjacency list
        for (auto& neighbors : adj) {
            std::sort(neighbors.begin(), neighbors.end());
            neighbors.erase(std::unique(neighbors.begin(), neighbors.end()), neighbors.end());
        }

        std::vector<glm::vec3> newPositions(outVertices.size());
        for (int iter = 0; iter < smoothingIterations; ++iter) {
            for (size_t i = 0; i < outVertices.size(); ++i) {
                glm::vec3 sum(0.0f);
                for (unsigned int n : adj[i]) {
                    sum += outVertices[n].position;
                }
                if (!adj[i].empty()) {
                    // Average of neighbors
                    glm::vec3 avg = sum / static_cast<float>(adj[i].size());
                    // Move halfway to the average
                    newPositions[i] = outVertices[i].position * 0.5f + avg * 0.5f;
                } else {
                    newPositions[i] = outVertices[i].position;
                }
            }
            // Apply new positions
            for (size_t i = 0; i < outVertices.size(); ++i) {
                outVertices[i].position = newPositions[i];
            }
        }
    }

    // 3. Compute smooth normals
    for (size_t i = 0; i < outIndices.size(); i += 3) {
        unsigned int i0 = outIndices[i];
        unsigned int i1 = outIndices[i+1];
        unsigned int i2 = outIndices[i+2];

        glm::vec3 v0 = outVertices[i0].position;
        glm::vec3 v1 = outVertices[i1].position;
        glm::vec3 v2 = outVertices[i2].position;

        glm::vec3 faceNormal = glm::normalize(glm::cross(v1 - v0, v2 - v0));

        outVertices[i0].normal += faceNormal;
        outVertices[i1].normal += faceNormal;
        outVertices[i2].normal += faceNormal;
    }

    // Normalize all normals
    for (auto& v : outVertices) {
        if (glm::length(v.normal) > 0.0001f) {
            v.normal = glm::normalize(v.normal);
        } else {
            v.normal = glm::vec3(0, 1, 0); // fallback
        }
    }

    // Since original voxel positions were integer (e.g. 0 to width), we center the mesh
    glm::vec3 center = volume.centerVoxel();
    for (auto& v : outVertices) {
        v.position -= center;
    }
}
