#pragma once
#include "IShape.h"
#include <memory>
#include <vector>

class CShapesMemento
{
public:
	CShapesMemento(const std::vector<std::unique_ptr<IShape>>& shapes,
		std::vector<size_t> selectedIndices);

	std::vector<std::unique_ptr<IShape>> ExtractShapes() const;

	const std::vector<size_t>& GetSelectedIndices() const;
	void SetSelectedIndices(std::vector<size_t> indices);

private:
	std::vector<std::unique_ptr<IShape>> m_shapes;
	std::vector<size_t> m_selectedIndices;
};
