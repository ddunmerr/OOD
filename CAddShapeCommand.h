#pragma once
#include "ICommand.h"
#include "IMemento.h"
#include "IShape.h"
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

class CAddShapeCommand : public ICommand
{
public:
	CAddShapeCommand(std::vector<std::unique_ptr<IShape>>& shapes,
		std::unique_ptr<IShape> newShape);
	void Execute() override;
	void Undo() override;

private:
	std::vector<std::unique_ptr<IShape>>& m_shapes;
	std::unique_ptr<IShape> m_newShape;
	size_t m_addedIndex = 0; // Для Undo
};
