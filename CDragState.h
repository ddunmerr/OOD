#pragma once
// #include "CCommandHistory.h"
#include "CShapeMemento.h"
#include "IMemento.h"
#include "IShape.h"
#include "IToolState.h"
#include <memory>
#include <vector>

class CCommandHistory; // Forward declaration

class CDragState : public IToolState
{
public:
	explicit CDragState(CCommandHistory& history);
	bool HandleEvent(const sf::Event& event, CSelectionController& selection) override;

private:
	CCommandHistory& m_history;
	bool m_isDragging = false;
	sf::Vector2f m_lastMousePos;
	sf::Vector2f m_startMousePos;

	std::vector<IShape*> m_draggedShapes;
	std::vector<std::unique_ptr<IMemento>> m_dragMementos;
};
