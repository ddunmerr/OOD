#include "CShapesMemento.h"

CShapesMemento::CShapesMemento(const std::vector<std::unique_ptr<IShape>>& shapes)
{
	m_shapes.reserve(shapes.size());
	for (const auto& shape : shapes)
	{
		if (shape)
		{
			m_shapes.push_back(shape->CreateCopy());
		}
	}
}

std::vector<std::unique_ptr<IShape>> CShapesMemento::ExtractShapes() const
{
	std::vector<std::unique_ptr<IShape>> copy;
	copy.reserve(m_shapes.size());
	for (const auto& shape : m_shapes)
	{
		if (shape)
		{
			copy.push_back(shape->CreateCopy());
		}
	}
	return copy;
}
