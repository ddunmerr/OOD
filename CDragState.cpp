#include "CDragState.h"
#include "CCommandHistory.h"
#include "CDragCommand.h"
#include "CSelectionController.h"
#include "consts.h"
#include <cmath>

CDragState::CDragState(CCommandHistory& history)
	: m_history(history)
{
}

bool CDragState::HandleEvent(const sf::Event& event, CSelectionController& selection)
{
	if (auto* mp = event.getIf<sf::Event::MouseButtonPressed>())
	{
		if (mp->button == sf::Mouse::Button::Left && mp->position.y >= BAR_HEIGHT && !selection.GetSelected().empty())
		{
			m_isDragging = true;
			m_lastMousePos = { static_cast<float>(mp->position.x),
				static_cast<float>(mp->position.y) };
			m_startMousePos = m_lastMousePos; // ← запоминаем стартовую позицию

			// Сохраняем memento всех выделенных фигур
			m_draggedShapes = selection.GetSelected();
			m_dragMementos.clear();
			for (IShape* shape : m_draggedShapes)
			{
				if (shape)
				{
					m_dragMementos.emplace_back(shape->CreateMemento());
				}
			}
			return true;
		}
	}
	else if (auto* mm = event.getIf<sf::Event::MouseMoved>())
	{
		if (!m_isDragging)
			return false;

		sf::Vector2f pos{ static_cast<float>(mm->position.x),
			static_cast<float>(mm->position.y) };
		float dx = pos.x - m_lastMousePos.x;
		float dy = pos.y - m_lastMousePos.y;

		for (IShape* shape : selection.GetSelected())
		{
			shape->Move(dx, dy);
		}

		m_lastMousePos = pos;
		return true;
	}
	else if (auto* mr = event.getIf<sf::Event::MouseButtonReleased>())
	{
		if (mr->button == sf::Mouse::Button::Left && m_isDragging)
		{
			m_isDragging = false;

			// Проверяем, было ли реальное перемещение
			sf::Vector2f endPos{ static_cast<float>(mr->position.x),
				static_cast<float>(mr->position.y) };
			float totalDx = endPos.x - m_startMousePos.x;
			float totalDy = endPos.y - m_startMousePos.y;

			if (std::abs(totalDx) > 0.001f || std::abs(totalDy) > 0.001f)
			{
				// Создаём команду перетаскивания и добавляем в историю
				auto cmd = std::make_unique<CDragCommand>(
					m_draggedShapes, std::move(m_dragMementos));
				m_history.ExecuteCommand(std::move(cmd));
			}

			m_draggedShapes.clear();
			m_dragMementos.clear();
			return true;
		}
	}

	return false;
}
