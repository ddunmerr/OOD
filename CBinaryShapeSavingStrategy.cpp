#include "CBinaryShapeSavingStrategy.h"
#include <algorithm>
#include <ranges>

void CBinaryShapeSavingStrategy::Save(std::ostream& out,
	const std::vector<std::unique_ptr<IShape>>& shapes)
{
	uint64_t count = shapes.size();
	out.write(reinterpret_cast<const char*>(&count), sizeof(count));

	std::ranges::for_each(shapes, [&out](const auto& shape) {
		shape->SaveToBinary(out);
	});
}
