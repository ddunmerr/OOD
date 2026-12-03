#include "CCommandHistory.h"

void CCommandHistory::ExecuteCommand(std::unique_ptr<ICommand> command)
{
	command->Execute();
	m_history.push_back(std::move(command));
}

void CCommandHistory::Undo()
{
	if (m_history.empty())
	{
		return;
	}

	auto command = std::move(m_history.back());
	m_history.pop_back();
	command->Undo();
}

bool CCommandHistory::CanUndo()
{
	return !m_history.empty();
}
