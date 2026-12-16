#pragma once
#include "CShapesMemento.h"
#include <memory>
#include <vector>

class CMementoHistory
{
public:
	void SaveState(std::unique_ptr<CShapesMemento> memento);
	std::unique_ptr<CShapesMemento> Undo();
	std::unique_ptr<CShapesMemento> Redo();

private:
	std::vector<std::unique_ptr<CShapesMemento>> m_history;
	size_t m_currentIndex = 0;
};
