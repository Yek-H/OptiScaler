#include "../../OptiScaler/mesh_lod/MeshLOD.h"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

namespace
{
void Require(bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}
}

int main()
{
    // A known static planar mesh with a boundary and interior vertices.
    constexpr unsigned int side = 17;
    std::vector<float> positions;
    std::vector<unsigned int> indices;
    for (unsigned int y = 0; y < side; ++y)
        for (unsigned int x = 0; x < side; ++x)
        {
            positions.push_back(static_cast<float>(x));
            positions.push_back(static_cast<float>(y));
            positions.push_back(0.0f);
        }
    for (unsigned int y = 0; y + 1 < side; ++y)
        for (unsigned int x = 0; x + 1 < side; ++x)
        {
            const unsigned int a = y * side + x;
            const unsigned int b = a + 1;
            const unsigned int c = a + side;
            const unsigned int d = c + 1;
            indices.insert(indices.end(), {a, b, c, b, d, c});
        }

    const auto originalPositions = positions;
    const auto originalIndices = indices;
    Require(!MeshLOD::Simplify(positions, indices, 0), "zero disables reduction");
    Require(!MeshLOD::Simplify(positions, indices, -1), "negative reduction rejected");
    Require(!MeshLOD::Simplify(positions, indices, 91), "reduction above 90 rejected");
    Require(!MeshLOD::Simplify(positions, indices, 50, 0.0f), "zero error rejected");
    Require(!MeshLOD::Simplify(positions, indices, 50, 1.01f), "error above one rejected");
    Require(!MeshLOD::Simplify(positions, indices, 50,
        std::numeric_limits<float>::quiet_NaN()), "NaN error rejected");
    Require(!MeshLOD::Simplify({}, indices, 50), "empty positions rejected");
    Require(!MeshLOD::Simplify(positions, {}, 50), "empty indices rejected");

    auto badIndices = indices;
    badIndices[0] = side * side;
    Require(!MeshLOD::Simplify(positions, badIndices, 50), "out-of-range index rejected");
    badIndices = indices;
    badIndices.pop_back();
    Require(!MeshLOD::Simplify(positions, badIndices, 50), "non-triangle index count rejected");
    badIndices = indices;
    badIndices[0] = badIndices[1];
    Require(!MeshLOD::Simplify(positions, badIndices, 50), "degenerate triangle rejected");

    auto badPositions = positions;
    badPositions[0] = std::numeric_limits<float>::infinity();
    Require(!MeshLOD::Simplify(badPositions, indices, 50), "nonfinite position rejected");
    badPositions = positions;
    badPositions.pop_back();
    Require(!MeshLOD::Simplify(badPositions, indices, 50), "non-float3 position array rejected");

    const auto small = MeshLOD::Simplify(positions, std::span<const unsigned int>(indices.data(), 3), 50);
    Require(!small, "single triangle unchanged");

    for (int percent : {25, 50, 75, 90})
    {
        const auto lod = MeshLOD::Simplify(positions, indices, percent);
        Require(lod.has_value(), "planar grid should simplify");
        Require(!lod->empty() && lod->size() < indices.size() && lod->size() % 3 == 0,
                "result is a smaller triangle list");
        for (unsigned int index : *lod)
            Require(index < side * side, "result index remains valid");

        const auto repeat = MeshLOD::Simplify(positions, indices, percent);
        Require(repeat == lod, "repeated simplification is deterministic");

        // LockBorder should preserve the boundary of this controlled grid.
        std::vector<bool> used(side * side, false);
        for (unsigned int index : *lod)
            used[index] = true;
        for (unsigned int y = 0; y < side; ++y)
            for (unsigned int x = 0; x < side; ++x)
                if (x == 0 || y == 0 || x + 1 == side || y + 1 == side)
                    Require(used[y * side + x], "grid boundary vertex preserved");

        std::cout << percent << "% requested: " << indices.size() / 3
                  << " -> " << lod->size() / 3 << " triangles\n";
    }

    Require(positions == originalPositions, "original positions unchanged");
    Require(indices == originalIndices, "original indices unchanged");
    std::cout << "All mesh LOD checks passed\n";
    return EXIT_SUCCESS;
}
