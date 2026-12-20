#pragma once
#include "IShape.h"
#include "IShapeBuildingBuilder.h"
#include <iostream>

class CShapeLoadingTemplateMethod
{
public:
	virtual ~CShapeLoadingTemplateMethod() = default;

	void Load(std::istream& in, IShapeBuildingBuilder& builder);
	virtual std::unique_ptr<IShape> ReadShape(std::istream& in) = 0;

protected:
	virtual bool ReadHeader(std::istream& in) = 0;
	virtual size_t GetShapeCount() const = 0;
};
