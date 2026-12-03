#include "CDragCommand.h"

CDragCommand::CDragCommand(std::vector<IShape*> shapes,
	std::vector<std::unique_ptr<CShapeMemento>> mementos)
	: m_shapes(std::move(shapes))
	, m_mementos(std::move(mementos))
{
}

void CDragCommand::Execute()
{
}

void CDragCommand::Undo()
{
	if (m_shapes.size() != m_mementos.size())
		return;
	for (size_t i = 0; i < m_shapes.size(); ++i)
	{
		if (m_shapes[i] && m_mementos[i])
		{
			m_shapes[i]->RestoreFromMemento(*m_mementos[i]);
		}
	}
}
