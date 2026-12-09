#pragma once
#include "ICommand.h"
#include <memory>
#include <vector>

class CCommandHistory
{
public:
	void ExecuteCommand(std::unique_ptr<ICommand> command);
	void Undo();

private:
	std::vector<std::unique_ptr<ICommand>> m_history;
};
