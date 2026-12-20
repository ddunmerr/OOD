#pragma once
#include "IShape.h"

class IShapeBuildingBuilder
{
public:
	virtual ~IShapeBuildingBuilder() = default;

	virtual void AddShape(std::unique_ptr<IShape> shape) = 0;
	virtual std::vector<std::unique_ptr<IShape>> Build() = 0;
};
