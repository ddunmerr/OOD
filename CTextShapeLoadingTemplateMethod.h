#pragma once
#include "CShapeLoadingTemplateMethod.h"

class CTextShapeLoadingTemplateMethod : public CShapeLoadingTemplateMethod
{
protected:
	bool ReadHeader(std::istream& in) override;
	size_t GetShapeCount() const override;
	std::unique_ptr<IShape> ReadShape(std::istream& in) override;

private:
	size_t m_shapeCount = 0;
};
