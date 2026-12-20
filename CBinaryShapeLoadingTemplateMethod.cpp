#include "CBinaryShapeLoadingTemplateMethod.h"
#include "CCircle.h"
#include "CCompositeShape.h"
#include "CRectangle.h"
#include "CTriangle.h"
#include <cstdint>

namespace
{
constexpr uint32_t MAGIC = 0x5343454E; // "SCEN"
constexpr uint32_t SUPPORTED_VERSION = 1;

constexpr uint8_t TYPE_TRIANGLE = 0;
constexpr uint8_t TYPE_RECTANGLE = 1;
constexpr uint8_t TYPE_CIRCLE = 2;
constexpr uint8_t TYPE_COMPOSITE = 3;

template <typename T>
bool ReadBinary(std::istream& in, T& value)
{
	in.read(reinterpret_cast<char*>(&value), sizeof(T));
	return in.good();
}

bool ReadPoint(std::istream& in, CPoint& point)
{
	double x, y;
	if (!ReadBinary(in, x) || !ReadBinary(in, y))
	{
		return false;
	}
	point = CPoint(x, y);
	return true;
}
} // namespace

bool CBinaryShapeLoadingTemplateMethod::ReadHeader(std::istream& in)
{
	uint32_t magic;
	if (!ReadBinary(in, magic) || magic != MAGIC)
	{
		return false;
	}

	uint32_t version;
	if (!ReadBinary(in, version) || version != SUPPORTED_VERSION)
	{
		return false;
	}

	uint64_t count;
	if (!ReadBinary(in, count))
	{
		return false;
	}

	m_shapeCount = static_cast<size_t>(count);
	return true;
}

size_t CBinaryShapeLoadingTemplateMethod::GetShapeCount() const
{
	return m_shapeCount;
}

std::unique_ptr<IShape> CBinaryShapeLoadingTemplateMethod::ReadShape(std::istream& in)
{
	uint8_t type;
	if (!ReadBinary(in, type))
	{
		return nullptr;
	}

	switch (type)
	{
	case TYPE_TRIANGLE: {
		CPoint v1, v2, v3;
		uint32_t outlineColor, fillColor;
		double thickness;

		if (!ReadPoint(in, v1) || !ReadPoint(in, v2) || !ReadPoint(in, v3)
			|| !ReadBinary(in, outlineColor) || !ReadBinary(in, fillColor)
			|| !ReadBinary(in, thickness))
		{
			return nullptr;
		}

		auto shape = std::make_unique<CTriangle>(v1, v2, v3, outlineColor, fillColor);
		shape->SetOutlineThickness(thickness);
		return shape;
	}

	case TYPE_RECTANGLE: {
		CPoint leftTop;
		double width, height;
		uint32_t outlineColor, fillColor;
		double thickness;

		if (!ReadPoint(in, leftTop) || !ReadBinary(in, width) || !ReadBinary(in, height)
			|| !ReadBinary(in, outlineColor) || !ReadBinary(in, fillColor)
			|| !ReadBinary(in, thickness))
		{
			return nullptr;
		}

		auto shape = std::make_unique<CRectangle>(leftTop, width, height, outlineColor, fillColor);
		shape->SetOutlineThickness(thickness);
		return shape;
	}

	case TYPE_CIRCLE: {
		CPoint center;
		double radius;
		uint32_t outlineColor, fillColor;
		double thickness;

		if (!ReadPoint(in, center) || !ReadBinary(in, radius)
			|| !ReadBinary(in, outlineColor) || !ReadBinary(in, fillColor)
			|| !ReadBinary(in, thickness))
		{
			return nullptr;
		}

		auto shape = std::make_unique<CCircle>(center, radius, outlineColor, fillColor);
		shape->SetOutlineThickness(thickness);
		return shape;
	}

	case TYPE_COMPOSITE: {
		uint64_t childCount;
		if (!ReadBinary(in, childCount))
		{
			return nullptr;
		}

		auto composite = std::make_unique<CCompositeShape>();
		for (uint64_t i = 0; i < childCount; ++i)
		{
			auto child = ReadShape(in);
			if (child)
			{
				composite->Add(std::move(child));
			}
		}
		return composite;
	}

	default:
		return nullptr;
	}
}
