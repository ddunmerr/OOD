#include "CShapeSceneBuilder.h"

void CShapeSceneBuilder::AddShape(std::unique_ptr<IShape> shape)
{
	if (shape)
	{
		m_shapes.push_back(std::move(shape));
	}
}

std::vector<std::unique_ptr<IShape>> CShapeSceneBuilder::Build()
{
	return std::move(m_shapes);
}
