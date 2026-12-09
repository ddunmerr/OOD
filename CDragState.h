#pragma once
#include "CMementoHistory.h"
#include "CShapesMemento.h"
#include "IShape.h"
#include "IToolState.h"
#include <memory>
#include <vector>

class CDragState : public IToolState
{
public:
	explicit CDragState(CMementoHistory& history);
	bool HandleEvent(const sf::Event& event, CSelectionController& selection) override;

private:
	CMementoHistory& m_history;

	bool m_isDragging = false;
	sf::Vector2f m_lastMousePos;
	sf::Vector2f m_startMousePos;

	std::unique_ptr<CShapesMemento> m_pendingSnapshot;
};
