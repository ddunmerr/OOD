#pragma once
#include "IShapeVisitor.h"
#include <cstdint>

class COutlineColorVisitor : public IShapeVisitor
{
public:
	explicit COutlineColorVisitor(uint32_t color)
		: m_color(color)
	{
	}

	void Visit(CTriangle& triangle) override;
	void Visit(CRectangle& rectangle) override;
	void Visit(CCircle& circle) override;
	void Visit(CCompositeShape& composite) override;

private:
	uint32_t m_color;
};
