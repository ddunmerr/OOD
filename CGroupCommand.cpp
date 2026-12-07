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
	m_originalIndices.clear();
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
				m_originalIndices.push_back(i);
				break;
			}
		}
	}
	std::sort(m_originalIndices.begin(), m_originalIndices.end());
	m_originalIndices.erase(
		std::unique(m_originalIndices.begin(), m_originalIndices.end()),
		m_originalIndices.end());

	if (m_originalIndices.empty())
	{
		return;
	}

	std::vector<std::unique_ptr<IShape>> taken;
	for (auto it = m_originalIndices.rbegin(); it != m_originalIndices.rend(); ++it)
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

	m_compositeIndex = m_shapes.size();
	m_shapes.push_back(std::move(composite));
}

void CGroupCommand::Undo()
{
	if (m_compositeIndex >= m_shapes.size() || !m_shapes[m_compositeIndex])
	{
		return;
	}

	auto* composite = dynamic_cast<CCompositeShape*>(m_shapes[m_compositeIndex].get());
	if (!composite)
	{
		return;
	}

	auto children = composite->ReleaseChildren();
	m_shapes.erase(m_shapes.begin() + m_compositeIndex);

	for (size_t i = 0; i < m_originalIndices.size() && i < children.size(); ++i)
	{
		size_t idx = std::min(m_originalIndices[i], m_shapes.size());
		m_shapes.insert(m_shapes.begin() + idx, std::move(children[i]));
	}
}
