#pragma once
#include "stdafx.h"
#include "CPoint.h"
#include "IShapeVisitor.h"
#include "ISolidShape.h"
#include "ShapeFormatter.h"
#include <algorithm>

class CTriangle : public ISolidShape
{
public:
	CTriangle(const CPoint& vertex1, const CPoint& vertex2, const CPoint& vertex3,
		uint32_t outlineColor, uint32_t fillColor, double outlineThickness);

	double GetArea() const override;
	double GetPerimeter() const override;
	std::string ToString() const override;
	uint32_t GetOutlineColor() const override;
	uint32_t GetFillColor() const override;
	double GetOutlineThickness() const;

	CPoint GetVertex1() const;
	CPoint GetVertex2() const;
	CPoint GetVertex3() const;

	void Draw(ICanvas& canvas) const override;

	bool ContainsPoint(const CPoint& point) const override;
	CRectD GetBounds() const override;
	void Move(double dx, double dy) override;

	void SetOutlineColor(uint32_t color) override;
	void SetFillColor(uint32_t color) override;
	void SetOutlineThickness(double thickness) override;

	std::unique_ptr<IShape> CreateCopy() const override;

	void Accept(IShapeVisitor& visitor) override;

	void SaveToText(std::ostream& out) const override;
	void SaveToBinary(std::ostream& out) const override;

private:
	double GetSideLength(const CPoint& point1, const CPoint& point2) const;

	CPoint m_vertex1;
	CPoint m_vertex2;
	CPoint m_vertex3;
	uint32_t m_outlineColor;
	uint32_t m_fillColor;
	double m_outlineThickness;
};
