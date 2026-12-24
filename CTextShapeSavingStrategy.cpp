#include "CTextShapeSavingStrategy.h"
#include <algorithm>
#include <ranges>

void CTextShapeSavingStrategy::Save(std::ostream& out,
	const std::vector<std::unique_ptr<IShape>>& shapes)
{
	out << shapes.size() << std::endl;

	std::ranges::for_each(shapes, [&out](const auto& shape) {
		shape->SaveToText(out);
	});
}
