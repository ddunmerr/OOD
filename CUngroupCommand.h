#pragma once
#include "CCompositeShape.h"
#include "ICommand.h"
#include "IShape.h"
#include <memory>
#include <vector>

class CUngroupCommand : public ICommand
{
public:
	CUngroupCommand(std::vector<std::unique_ptr<IShape>>& shapes, size_t compositeIndex);

	void Execute() override;

private:
	std::vector<std::unique_ptr<IShape>>& m_shapes;
	size_t m_compositeIndex;
};
