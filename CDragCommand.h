#pragma once
#include "CShapeMemento.h"
#include "ICommand.h"
#include "IMemento.h"
#include "IShape.h"
#include <memory>
#include <vector>

class IShape;

class CDragCommand : public ICommand
{
public:
	CDragCommand(std::vector<IShape*> shapes,
		std::vector<std::unique_ptr<IMemento>> mementos);
	void Execute() override;
	void Undo() override;

private:
	std::vector<IShape*> m_shapes;
	std::vector<std::unique_ptr<IMemento>> m_mementos;
};
