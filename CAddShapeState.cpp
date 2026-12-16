#include "CAddShapeState.h"
#include "CMementoHistory.h"
#include "CSelectionController.h"

CAddShapeState::CAddShapeState(std::string name, Creator creator, CMementoHistory& history)
	: m_name(std::move(name))
	, m_creator(std::move(creator))
	, m_history(history)
{
}

bool CAddShapeState::HandleEvent(const sf::Event& event, CSelectionController& selection)
{
	if (auto* mp = event.getIf<sf::Event::MouseButtonPressed>())
	{
		if (mp->button == sf::Mouse::Button::Left && m_creator)
		{
			sf::Vector2f pos(static_cast<float>(mp->position.x), static_cast<float>(mp->position.y));
			auto shape = m_creator(pos);
			if (shape)
			{
				auto cmd = std::make_unique<CAddShapeCommand>(selection.GetShapes(), std::move(shape));
				cmd->Execute();
				m_history.SaveState(std::make_unique<CShapesMemento>(
					selection.GetShapes(), selection.GetSelectedIndices()));
				return true;
			}
		}
	}
	return false;
}
