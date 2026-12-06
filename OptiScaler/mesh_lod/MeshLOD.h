#pragma once

#include <optional>
#include <span>
#include <vector>

namespace MeshLOD
{
// Simplify validated, static triangle-list geometry. Positions are tightly
// packed float3 values. Indices are zero-based relative to this position array.
// An empty optional means the original geometry must be used. The result only
// contains replacement indices; vertex data is never modified.
std::optional<std::vector<unsigned int>> Simplify(std::span<const float> positions,
                                                  std::span<const unsigned int> indices, int reductionPercent,
                                                  float maxError = 0.01f);
} // namespace MeshLOD
