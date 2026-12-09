#include "CMementoHistory.h"

void CMementoHistory::SaveState(std::unique_ptr<CShapesMemento> memento)
{
	if (memento)
	{
		m_history.push_back(std::move(memento));
	}
}

std::unique_ptr<CShapesMemento> CMementoHistory::Undo()
{
	if (m_history.empty())
	{
		return nullptr;
	}

	auto memento = std::move(m_history.back());
	m_history.pop_back();
	return memento;
}
