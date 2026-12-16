#include "CMementoHistory.h"

void CMementoHistory::SaveState(std::unique_ptr<CShapesMemento> memento)
{
	if (!memento)
	{
		return;
	}

	if (m_currentIndex + 1 < m_history.size())
	{
		m_history.erase(m_history.begin() + m_currentIndex + 1, m_history.end());
	}

	m_history.push_back(std::move(memento));
	m_currentIndex = m_history.size() - 1;
}

std::unique_ptr<CShapesMemento> CMementoHistory::Undo()
{
	if (m_currentIndex == 0)
	{
		return nullptr;
	}
	m_currentIndex--;
	auto memento = std::make_unique<CShapesMemento>(m_history[m_currentIndex]->ExtractShapes());
	return memento;
}

std::unique_ptr<CShapesMemento> CMementoHistory::Redo()
{
	if (m_currentIndex + 1 >= m_history.size())
	{
		return nullptr;
	}

	++m_currentIndex;
	return std::make_unique<CShapesMemento>(m_history[m_currentIndex]->ExtractShapes());
}
