#pragma once
#include "CPoint.h"
#include "CShapeLoadingTemplateMethod.h"

class CBinaryShapeLoadingTemplateMethod : public CShapeLoadingTemplateMethod
{
protected:
	bool ReadHeader(std::istream& in) override;
	size_t GetShapeCount() const override;
	std::unique_ptr<IShape> ReadShape(std::istream& in) override;

private:
	size_t m_shapeCount = 0;

	template <typename T>
	bool ReadBinary(std::istream& in, T& value);

	bool ReadPoint(std::istream& in, CPoint& point);
};
