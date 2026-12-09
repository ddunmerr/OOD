#pragma once
#include "IShape.h"
#include <memory>
#include <vector>

class CShapesMemento
{
public:
	explicit CShapesMemento(const std::vector<std::unique_ptr<IShape>>& shapes);

	std::vector<std::unique_ptr<IShape>> CopyShapes() const;

private:
	std::vector<std::unique_ptr<IShape>> m_shapes;
};
