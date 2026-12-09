#include "CDragState.h"
#include "CMementoHistory.h"
#include "CSelectionController.h"
#include "consts.h"
#include <cmath>

CDragState::CDragState(CMementoHistory& history)
	: m_history(history)
{
}

bool CDragState::HandleEvent(const sf::Event& event, CSelectionController& selection)
{
	if (auto* mp = event.getIf<sf::Event::MouseButtonPressed>();
		mp && mp->button == sf::Mouse::Button::Left
		&& mp->position.y >= BAR_HEIGHT
		&& !selection.GetSelected().empty())
	{
		m_isDragging = true;
		m_lastMousePos = { static_cast<float>(mp->position.x),
			static_cast<float>(mp->position.y) };
		m_startMousePos = m_lastMousePos;

		m_pendingSnapshot = std::make_unique<CShapesMemento>(selection.GetShapes());
		return true;
	}

	if (auto* mm = event.getIf<sf::Event::MouseMoved>(); mm && m_isDragging)
	{
		sf::Vector2f pos{ static_cast<float>(mm->position.x),
			static_cast<float>(mm->position.y) };
		float dx = pos.x - m_lastMousePos.x;
		float dy = pos.y - m_lastMousePos.y;

		for (IShape* shape : selection.GetSelected())
		{
			if (shape)
			{
				shape->Move(dx, dy);
			}
		}

		m_lastMousePos = pos;
		return true;
	}

	if (auto* mr = event.getIf<sf::Event::MouseButtonReleased>();
		mr && mr->button == sf::Mouse::Button::Left && m_isDragging)
	{
		m_isDragging = false;

		float totalDx = static_cast<float>(mr->position.x) - m_startMousePos.x;
		float totalDy = static_cast<float>(mr->position.y) - m_startMousePos.y;

		if (std::abs(totalDx) > 0.01f || std::abs(totalDy) > 0.01f)
		{
			m_history.SaveState(std::move(m_pendingSnapshot));
		}

		m_pendingSnapshot.reset();
		return true;
	}

	return false;
}
