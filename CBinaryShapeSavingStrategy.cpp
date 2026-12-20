#include "CBinaryShapeSavingStrategy.h"
#include "CCircle.h"
#include "CCompositeShape.h"
#include "CRectangle.h"
#include "CTriangle.h"
#include <cstdint>

template <typename T>
void CBinaryShapeSavingStrategy::WriteBinary(std::ostream& out, const T& value)
{
	out.write(reinterpret_cast<const char*>(&value), sizeof(T));
}

void CBinaryShapeSavingStrategy::Save(std::ostream& out,
	const std::vector<std::unique_ptr<IShape>>& shapes)
{
	uint64_t count = shapes.size();
	WriteBinary(out, count);

	for (const auto& shape : shapes)
	{
		if (!shape)
		{
			continue;
		}
		WriteShape(out, *shape);
	}
}

void CBinaryShapeSavingStrategy::WritePoint(std::ostream& out, const CPoint& point)
{
	WriteBinary(out, point.GetX());
	WriteBinary(out, point.GetY());
}

void CBinaryShapeSavingStrategy::WriteShape(std::ostream& out, const IShape& shape)
{
	if (const auto* triangle = dynamic_cast<const CTriangle*>(&shape))
	{
		WriteBinary(out, TYPE_TRIANGLE);
		WritePoint(out, triangle->GetVertex1());
		WritePoint(out, triangle->GetVertex2());
		WritePoint(out, triangle->GetVertex3());
		WriteBinary(out, triangle->GetOutlineColor());
		WriteBinary(out, triangle->GetFillColor());
		WriteBinary(out, triangle->GetOutlineThickness());
	}
	else if (const auto* rect = dynamic_cast<const CRectangle*>(&shape))
	{
		WriteBinary(out, TYPE_RECTANGLE);
		WritePoint(out, rect->GetLeftTop());
		WriteBinary(out, rect->GetWidth());
		WriteBinary(out, rect->GetHeight());
		WriteBinary(out, rect->GetOutlineColor());
		WriteBinary(out, rect->GetFillColor());
		WriteBinary(out, rect->GetOutlineThickness());
	}
	else if (const auto* circle = dynamic_cast<const CCircle*>(&shape))
	{
		WriteBinary(out, TYPE_CIRCLE);
		WritePoint(out, circle->GetCenter());
		WriteBinary(out, circle->GetRadius());
		WriteBinary(out, circle->GetOutlineColor());
		WriteBinary(out, circle->GetFillColor());
		WriteBinary(out, circle->GetOutlineThickness());
	}
	else if (const auto* composite = dynamic_cast<const CCompositeShape*>(&shape))
	{
		WriteBinary(out, TYPE_COMPOSITE);
		uint64_t childCount = composite->GetChildren().size();
		WriteBinary(out, childCount);

		for (const auto& child : composite->GetChildren())
		{
			if (child)
			{
				WriteShape(out, *child);
			}
		}
	}
}
