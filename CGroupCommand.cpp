#include "CGroupCommand.h"
#include "CCompositeShape.h"
#include "consts.h"
#include <algorithm>

CGroupCommand::CGroupCommand(std::vector<std::unique_ptr<IShape>>& shapes,
	std::vector<IShape*> shapesToGroup)
	: m_shapes(shapes)
	, m_shapesToGroup(std::move(shapesToGroup))
{
}

void CGroupCommand::Execute()
{
	std::vector<size_t> indices;
	for (IShape* ptr : m_shapesToGroup)
	{
		if (!ptr)
		{
			continue;
		}
		for (size_t i = 0; i < m_shapes.size(); ++i)
		{
			if (m_shapes[i].get() == ptr)
			{
				indices.push_back(i);
				break;
			}
		}
	}

	std::sort(indices.begin(), indices.end());
	indices.erase(std::unique(indices.begin(), indices.end()), indices.end());

	if (indices.size() < MIN_SHAPES_FOR_GROUP)
	{
		return;
	}

	// Извлекаем с конца, чтобы индексы не сбивались
	std::vector<std::unique_ptr<IShape>> taken;
	for (auto it = indices.rbegin(); it != indices.rend(); ++it)
	{
		taken.push_back(std::move(m_shapes[*it]));
		m_shapes.erase(m_shapes.begin() + *it);
	}
	std::reverse(taken.begin(), taken.end());

	auto composite = std::make_unique<CCompositeShape>();
	for (auto& shape : taken)
	{
		composite->Add(std::move(shape));
	}

	m_shapes.push_back(std::move(composite));
}
