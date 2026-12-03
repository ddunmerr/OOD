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

	for (IShape* s : m_shapes)
	{
		if (s)
		{
			m_action(s);
		}
	}
}

void CModifyShapesCommand::Execute()
{
	if (!m_action)
		return;

	// Сохраняем состояние ПЕРЕД изменением
	m_mementos.clear();
	for (IShape* s : m_shapes)
	{
		if (s)
			m_mementos.push_back(s->CreateMemento());
	}

	// Выполняем действие
	for (IShape* s : m_shapes)
	{
		if (s)
			m_action(s);
	}
}

void CModifyShapesCommand::Undo()
{
	if (m_mementos.size() != m_shapes.size())
		return;

	// Восстанавливаем состояние
	for (size_t i = 0; i < m_shapes.size(); ++i)
	{
		if (m_shapes[i] && m_mementos[i])
		{
			m_shapes[i]->RestoreFromMemento(*m_mementos[i]);
		}
	}
}
