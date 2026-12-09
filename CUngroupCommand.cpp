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

	auto children = composite->ReleaseChildren();

	m_shapes.erase(m_shapes.begin() + m_compositeIndex);

	for (size_t i = 0; i < children.size(); ++i)
	{
		m_shapes.insert(m_shapes.begin() + m_compositeIndex + i, std::move(children[i]));
	}
}
