#include "CGroupCommand.h"
#include <algorithm>

CGroupCommand::CGroupCommand(std::vector<std::unique_ptr<IShape>>& shapes,
	std::vector<IShape*> shapesToGroup)
	: m_shapes(shapes)
	, m_shapesToGroup(std::move(shapesToGroup))
{
}

void CGroupCommand::Execute()
{
	auto composite = std::make_unique<CCompositeShape>();
	m_extractedShapes.clear();
	m_originalIndices.clear();

	for (IShape* shapePtr : m_shapesToGroup)
	{
		if (!shapePtr)
		{
			continue;
		}

		for (size_t i = 0; i < m_shapes.size(); ++i)
		{
			if (m_shapes[i].get() == shapePtr)
			{
				m_originalIndices.push_back(i);
				break;
			}
		}
	}

	if (m_originalIndices.empty())
	{
		return;
	}

	std::sort(m_originalIndices.rbegin(), m_originalIndices.rend());

	for (size_t idx : m_originalIndices)
	{
		if (idx < m_shapes.size() && m_shapes[idx])
		{
			m_extractedShapes.push_back(std::move(m_shapes[idx]));
			m_shapes.erase(m_shapes.begin() + idx);
		}
	}

	for (auto& shape : m_extractedShapes)
	{
		if (shape)
		{
			composite->Add(std::move(shape));
		}
	}

	m_compositeIndex = m_shapes.size();
	m_shapes.push_back(std::move(composite));
}

void CGroupCommand::Undo()
{
	if (m_compositeIndex < m_shapes.size())
	{
		m_shapes.erase(m_shapes.begin() + m_compositeIndex);
	}

	std::sort(m_originalIndices.begin(), m_originalIndices.end());

	for (size_t i = 0; i < m_originalIndices.size(); ++i)
	{
		size_t idx = m_originalIndices[i];
		m_shapes.insert(m_shapes.begin() + idx, std::move(m_extractedShapes[i]));
	}

	m_extractedShapes.clear();
	m_originalIndices.clear();
}
