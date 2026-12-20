#pragma once
#include "IShape.h"
#include "IShapeBuildingBuilder.h"
#include <iostream>

class CShapeLoadingTemplateMethod
{
public:
	virtual ~CShapeLoadingTemplateMethod() = default;

	// Шаблонный метод — не переопределяется
	void Load(std::istream& in, IShapeBuildingBuilder& builder);

protected:
	virtual bool ReadHeader(std::istream& in) = 0;
	virtual size_t GetShapeCount() const = 0;
	virtual std::unique_ptr<IShape> ReadShape(std::istream& in) = 0;
	virtual void Finalize() {} // хук
};
