#pragma once
#include "CShapeMemento.h"
#include "ICommand.h"
#include "IShape.h"
#include <memory>
#include <vector>

class CDragCommand : public ICommand
{
public:
	CDragCommand(std::vector<IShape*> shapes,
		std::vector<std::unique_ptr<CShapeMemento>> mementos);
	void Execute() override;
	void Undo() override;

private:
	std::vector<IShape*> m_shapes;
	std::vector<std::unique_ptr<CShapeMemento>> m_mementos;
};
