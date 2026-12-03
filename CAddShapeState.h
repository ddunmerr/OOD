#pragma once
#include "CAddShapeCommand.h"
// #include "CCommandHistory.h"
#include "IToolState.h"
#include <functional>
#include <string>

class CCommandHistory; // Forward declaration

class CAddShapeState : public IToolState
{
public:
	using Creator = std::function<std::unique_ptr<IShape>(sf::Vector2f)>;

	CAddShapeState(std::string name, Creator creator, CCommandHistory& history);
	bool HandleEvent(const sf::Event& event, CSelectionController& selection) override;

private:
	std::string m_name;
	Creator m_creator;
	CCommandHistory& m_history;
};
