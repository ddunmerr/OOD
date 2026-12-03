#pragma once
// #include "CCommandHistory.h"
#include "CFillColorVisitor.h"
#include "CModifyShapesCommand.h"
#include "COutlineColorVisitor.h"
#include "CThicknessVisitor.h"
#include "IToolState.h"
#include <functional>

class CCommandHistory; // Forward declaration

class CFillState : public IToolState
{
public:
	using ColorGetter = std::function<uint32_t()>;
	using ThicknessGetter = std::function<double()>;

	CFillState(ColorGetter getOutline, ColorGetter getFill, ThicknessGetter getThickness, CCommandHistory& history);
	bool HandleEvent(const sf::Event& event, CSelectionController& selection) override;

private:
	ColorGetter m_getOutlineColor;
	ColorGetter m_getFillColor;
	ThicknessGetter m_getThickness;
	CCommandHistory& m_history;
};
