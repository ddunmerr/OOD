#include "CFillState.h"
#include "CMementoHistory.h"
#include "CModifyShapesCommand.h"
#include "CSelectionController.h"

CFillState::CFillState(ColorGetter getOutline, ColorGetter getFill, ThicknessGetter getThickness, CMementoHistory& history)
	: m_getOutlineColor(std::move(getOutline))
	, m_getFillColor(std::move(getFill))
	, m_getThickness(std::move(getThickness))
	, m_history(history)
{
}

bool CFillState::HandleEvent(const sf::Event& event, CSelectionController& selection)
{
	if (auto* mp = event.getIf<sf::Event::MouseButtonPressed>())
	{
		if (mp->button == sf::Mouse::Button::Left)
		{
			IShape* hit = selection.FindTopmostShapeAt(CPoint(mp->position.x, mp->position.y));
			if (hit)
			{
				auto cmd = std::make_unique<CModifyShapesCommand>(
					std::vector<IShape*>{ hit },
					[this](IShape* shape) {
						COutlineColorVisitor outlineVisitor(m_getOutlineColor());
						CFillColorVisitor fillVisitor(m_getFillColor());
						CThicknessVisitor thicknessVisitor(m_getThickness());

						shape->Accept(outlineVisitor);
						shape->Accept(fillVisitor);
						shape->Accept(thicknessVisitor);
					});
				cmd->Execute();
				m_history.SaveState(std::make_unique<CShapesMemento>(
					selection.GetShapes(), selection.GetSelectedIndices()));
				return true;
			}
		}
	}
	return false;
}
