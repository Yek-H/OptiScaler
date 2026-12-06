#include "MeshLOD.h"
#include "../../external/meshoptimizer/src/meshoptimizer.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <new>

namespace MeshLOD
{
std::optional<std::vector<unsigned int>> Simplify(
    std::span<const float> positions,
    std::span<const unsigned int> indices,
    int reductionPercent,
    float maxError)
{
    if (reductionPercent <= 0 || reductionPercent > 90 ||
        !std::isfinite(maxError) || maxError <= 0.0f || maxError > 1.0f)
        return std::nullopt;

    if (positions.empty() || positions.size() % 3 != 0 ||
        indices.size() < 6 || indices.size() % 3 != 0)
        return std::nullopt;

    const std::size_t vertexCount = positions.size() / 3;
    if (vertexCount > (std::numeric_limits<unsigned int>::max)() ||
        indices.size() > (std::numeric_limits<unsigned int>::max)())
        return std::nullopt;

    for (float value : positions)
        if (!std::isfinite(value))
            return std::nullopt;

    for (unsigned int index : indices)
        if (index >= vertexCount)
            return std::nullopt;

    // Degenerate input triangles are not part of the initial supported scope.
    for (std::size_t i = 0; i < indices.size(); i += 3)
        if (indices[i] == indices[i + 1] || indices[i] == indices[i + 2] ||
            indices[i + 1] == indices[i + 2])
            return std::nullopt;

    const std::size_t triangleCount = indices.size() / 3;
    const std::size_t retained = static_cast<std::size_t>(100 - reductionPercent);

    // Keep at least one triangle; calculate without overflowing the product.
    const std::size_t targetTriangles = (std::max<std::size_t>)(
        1, (triangleCount / 100) * retained +
               ((triangleCount % 100) * retained) / 100);
    const std::size_t targetIndices = targetTriangles * 3;

    try
    {
        // meshopt_simplify requires capacity for the ORIGINAL index count.
        std::vector<unsigned int> result(indices.size());
        float resultError = 0.0f;

        const std::size_t count = meshopt_simplify(
            result.data(), indices.data(), indices.size(), positions.data(),
            vertexCount, sizeof(float) * 3, targetIndices, maxError,
            meshopt_SimplifyLockBorder, &resultError);

        if (count == 0 || count >= indices.size() || count % 3 != 0 ||
            !std::isfinite(resultError) || resultError < 0.0f ||
            resultError > maxError)
            return std::nullopt;

        result.resize(count);
        for (unsigned int index : result)
            if (index >= vertexCount)
                return std::nullopt;

        return result;
    }
    catch (const std::bad_alloc&)
    {
        return std::nullopt;
    }
}
} // namespace MeshLOD
