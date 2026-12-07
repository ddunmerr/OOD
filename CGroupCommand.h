#pragma once
#include "CCompositeShape.h"
#include "ICommand.h"
#include "IShape.h"
#include <memory>
#include <vector>

class CGroupCommand : public ICommand
{
public:
	CGroupCommand(std::vector<std::unique_ptr<IShape>>& shapes,
		std::vector<IShape*> shapesToGroup);

	void Execute() override;
	void Undo() override;

private:
	std::vector<std::unique_ptr<IShape>>& m_shapes;
	std::vector<IShape*> m_shapesToGroup;

	std::vector<size_t> m_originalIndices;
	std::vector<std::unique_ptr<IShape>> m_extractedShapes;
	size_t m_compositeIndex = 0;
};
