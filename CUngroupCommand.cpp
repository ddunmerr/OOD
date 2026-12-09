#include "CUngroupCommand.h"
#include <algorithm>

CUngroupCommand::CUngroupCommand(std::vector<std::unique_ptr<IShape>>& shapes, size_t compositeIndex)
	: m_shapes(shapes)
	, m_compositeIndex(compositeIndex)
{
}

void CUngroupCommand::Execute()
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

	m_extractedChildren = composite->ReleaseChildren();
	if (m_extractedChildren.empty())
	{
		m_shapes.erase(m_shapes.begin() + m_compositeIndex);
		return;
	}

	m_shapes.erase(m_shapes.begin() + m_compositeIndex);

	for (size_t i = 0; i < m_extractedChildren.size(); ++i)
	{
		m_shapes.insert(m_shapes.begin() + m_compositeIndex + i, std::move(m_extractedChildren[i]));
		m_insertedIndices.push_back(m_compositeIndex + i);
	}

	m_extractedChildren.clear();
}

void CUngroupCommand::Undo()
{
	auto newComposite = std::make_unique<CCompositeShape>();

	std::vector<size_t> sortedIndices = m_insertedIndices;
	std::sort(sortedIndices.rbegin(), sortedIndices.rend());

	for (size_t idx : sortedIndices)
	{
		if (idx < m_shapes.size() && m_shapes[idx])
		{
			auto child = std::move(m_shapes[idx]);
			m_shapes.erase(m_shapes.begin() + idx);
			newComposite->Add(std::move(child));
		}
	}

	size_t insertPos = std::min(m_compositeIndex, m_shapes.size());
	m_shapes.insert(m_shapes.begin() + insertPos, std::move(newComposite));

	m_insertedIndices.clear();
}
