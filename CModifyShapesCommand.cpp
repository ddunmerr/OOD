#include "CModifyShapesCommand.h"

CModifyShapesCommand::CModifyShapesCommand(const std::vector<IShape*>& shapes, Action action)
	: m_shapes(shapes)
	, m_action(std::move(action))
{
}

void CModifyShapesCommand::Execute()
{
	if (!m_action)
	{
		return;
	}

	m_mementos.clear();
	for (IShape* shape : m_shapes)
	{
		if (shape)
		{
			m_mementos.push_back(shape->CreateMemento());
		}
	}

	for (IShape* shape : m_shapes)
	{
		if (shape)
		{
			m_action(shape);
		}
	}
}

void CModifyShapesCommand::Undo()
{
	if (m_mementos.size() != m_shapes.size())
	{
		return;
	}

	// Восстанавливаем состояние
	for (size_t i = 0; i < m_shapes.size(); ++i)
	{
		if (m_shapes[i] && m_mementos[i])
		{
			m_shapes[i]->RestoreFromMemento(*m_mementos[i]);
		}
	}
}
