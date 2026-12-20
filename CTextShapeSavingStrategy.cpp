#include "CTextShapeSavingStrategy.h"
#include "CCircle.h"
#include "CCompositeShape.h"
#include "CRectangle.h"
#include "CShapeSavingContext.h"
#include "CTriangle.h"
#include <fstream>
#include <iomanip>
#include <sstream>

void CTextShapeSavingStrategy::Save(std::ostream& out,
	const std::vector<std::unique_ptr<IShape>>& shapes)
{
	out << shapes.size() << '\n';

	for (const auto& shape : shapes)
	{
		if (!shape)
		{
			continue;
		}
		WriteShape(out, *shape);
	}
}

void CTextShapeSavingStrategy::WriteShape(std::ostream& out, const IShape& shape)
{
	if (const auto* triangle = dynamic_cast<const CTriangle*>(&shape))
	{
		out << TRIANGLE_STRING << ' '
			<< triangle->GetVertex1().GetX() << ' '
			<< triangle->GetVertex1().GetY() << ' '
			<< triangle->GetVertex2().GetX() << ' '
			<< triangle->GetVertex2().GetY() << ' '
			<< triangle->GetVertex3().GetX() << ' '
			<< triangle->GetVertex3().GetY() << ' '
			<< triangle->GetOutlineColor() << ' '
			<< triangle->GetFillColor() << ' '
			<< triangle->GetOutlineThickness() << '\n';
	}
	else if (const auto* rect = dynamic_cast<const CRectangle*>(&shape))
	{
		out << RECTANGLE_STRING << ' '
			<< rect->GetLeftTop().GetX() << ' '
			<< rect->GetLeftTop().GetY() << ' '
			<< rect->GetWidth() << ' '
			<< rect->GetHeight() << ' '
			<< rect->GetOutlineColor() << ' '
			<< rect->GetFillColor() << ' '
			<< rect->GetOutlineThickness() << '\n';
	}
	else if (const auto* circle = dynamic_cast<const CCircle*>(&shape))
	{
		out << CIRCLE_STRING << ' '
			<< circle->GetCenter().GetX() << ' '
			<< circle->GetCenter().GetY() << ' '
			<< circle->GetRadius() << ' '
			<< circle->GetOutlineColor() << ' '
			<< circle->GetFillColor() << ' '
			<< circle->GetOutlineThickness() << '\n';
	}
	else if (const auto* composite = dynamic_cast<const CCompositeShape*>(&shape))
	{
		out << COMPOSITE_STRING << ' ' << composite->GetChildren().size() << '\n';
		for (const auto& child : composite->GetChildren())
		{
			if (child)
			{
				WriteShape(out, *child);
			}
		}
	}
}
