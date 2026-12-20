#include "CTextShapeLoadingTemplateMethod.h"
#include "CCircle.h"
#include "CCompositeShape.h"
#include "CRectangle.h"
#include "CTriangle.h"
#include <string>

bool CTextShapeLoadingTemplateMethod::ReadHeader(std::istream& in)
{
	if (!(in >> m_shapeCount))
	{
		return false;
	}
	return true;
}

size_t CTextShapeLoadingTemplateMethod::GetShapeCount() const
{
	return m_shapeCount;
}

std::unique_ptr<IShape> CTextShapeLoadingTemplateMethod::ReadShape(std::istream& in)
{
	std::string type;
	if (!(in >> type))
	{
		return nullptr;
	}

	if (type == TRIANGLE_STRING)
	{
		double x1, y1, x2, y2, x3, y3;
		uint32_t outlineColor, fillColor;
		double thickness;

		if (!(in >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> outlineColor >> fillColor >> thickness))
		{
			return nullptr;
		}

		auto shape = std::make_unique<CTriangle>(
			CPoint(x1, y1), CPoint(x2, y2), CPoint(x3, y3),
			outlineColor, fillColor);
		shape->SetOutlineThickness(thickness);
		return shape;
	}

	if (type == RECTANGLE_STRING)
	{
		double x, y, width, height;
		uint32_t outlineColor, fillColor;
		double thickness;

		if (!(in >> x >> y >> width >> height >> outlineColor >> fillColor >> thickness))
		{
			return nullptr;
		}

		auto shape = std::make_unique<CRectangle>(
			CPoint(x, y), width, height,
			outlineColor, fillColor);
		shape->SetOutlineThickness(thickness);
		return shape;
	}

	if (type == CIRCLE_STRING)
	{
		double x, y, radius;
		uint32_t outlineColor, fillColor;
		double thickness;

		if (!(in >> x >> y >> radius >> outlineColor >> fillColor >> thickness))
		{
			return nullptr;
		}

		auto shape = std::make_unique<CCircle>(
			CPoint(x, y), radius,
			outlineColor, fillColor);
		shape->SetOutlineThickness(thickness);
		return shape;
	}

	if (type == COMPOSITE_STRING)
	{
		size_t childCount;
		if (!(in >> childCount))
		{
			return nullptr;
		}

		auto composite = std::make_unique<CCompositeShape>();
		for (size_t i = 0; i < childCount; ++i)
		{
			auto child = ReadShape(in);
			if (child)
			{
				composite->Add(std::move(child));
			}
		}
		return composite;
	}

	return nullptr;
}
