#pragma once
#include "CShapeMemento.h"
#include "ICommand.h"
#include "IMemento.h"
#include "IShape.h"
#include <functional>
#include <utility>
#include <vector>

class CModifyShapesCommand : public ICommand
{
public:
	using Action = std::function<void(IShape*)>;

	CModifyShapesCommand(const std::vector<IShape*>& shapes, Action action);
	void Execute() override;
	void Undo() override;

private:
	std::vector<IShape*> m_shapes;
	Action m_action;
	std::vector<std::unique_ptr<IMemento>> m_mementos; // Для Undo
};
