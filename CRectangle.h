#pragma once
#include "stdafx.h"
#include "CPoint.h"
#include "CShapesMemento.h"
#include "ISolidShape.h"
#include "ShapeFormatter.h"
#include "consts.h"

class CRectangle : public ISolidShape
{
public:
	CRectangle(const CPoint& leftTop, double width, double height,
		uint32_t outlineColor, uint32_t fillColor, double outlineThickness);

	double GetArea() const override;
	double GetPerimeter() const override;
	std::string ToString() const override;
	uint32_t GetOutlineColor() const override;
	uint32_t GetFillColor() const override;
	double GetOutlineThickness() const;

	CPoint GetLeftTop() const;
	CPoint GetRightBottom() const;
	double GetWidth() const;
	double GetHeight() const;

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
	CPoint m_leftTop;
	double m_width;
	double m_height;
	uint32_t m_outlineColor;
	uint32_t m_fillColor;
	double m_outlineThickness;
};
