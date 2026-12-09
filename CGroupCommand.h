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

private:
	std::vector<std::unique_ptr<IShape>>& m_shapes;
	std::vector<IShape*> m_shapesToGroup;
};
