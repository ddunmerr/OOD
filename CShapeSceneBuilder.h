#pragma once
#include "IShapeBuildingBuilder.h"

class CShapeSceneBuilder : public IShapeBuildingBuilder
{
public:
	void AddShape(std::unique_ptr<IShape> shape) override;

	std::vector<std::unique_ptr<IShape>> Build() override;

private:
	std::vector<std::unique_ptr<IShape>> m_shapes;
};
