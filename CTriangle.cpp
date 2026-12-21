#include "CTriangle.h"

CTriangle::CTriangle(const CPoint& vertex1, const CPoint& vertex2, const CPoint& vertex3,
	uint32_t outlineColor, uint32_t fillColor)
	: m_vertex1(vertex1)
	, m_vertex2(vertex2)
	, m_vertex3(vertex3)
	, m_outlineColor(outlineColor)
	, m_fillColor(fillColor)
	, m_outlineThickness(THIN_THICKNESS)
{
}

double CTriangle::GetSideLength(const CPoint& point1, const CPoint& point2) const
{
	double dx = point2.GetX() - point1.GetX();
	double dy = point2.GetY() - point1.GetY();
	return std::sqrt(dx * dx + dy * dy);
}

double CTriangle::GetArea() const
{
	double a = GetSideLength(m_vertex1, m_vertex2);
	double b = GetSideLength(m_vertex2, m_vertex3);
	double c = GetSideLength(m_vertex3, m_vertex1);
	double p = (a + b + c) / TWO_DOUBLE;
	return std::sqrt(p * (p - a) * (p - b) * (p - c));
}

double CTriangle::GetPerimeter() const
{
	return GetSideLength(m_vertex1, m_vertex2) + GetSideLength(m_vertex2, m_vertex3) + GetSideLength(m_vertex3, m_vertex1);
}

std::string CTriangle::ToString() const
{
	CShapeFormatter formatter;
	return formatter.FormatShape(TRIANGLE_STRING, *this);
}

uint32_t CTriangle::GetOutlineColor() const
{
	return m_outlineColor;
}

uint32_t CTriangle::GetFillColor() const
{
	return m_fillColor;
}

double CTriangle::GetOutlineThickness() const
{
	return m_outlineThickness;
}

void CTriangle::Draw(ICanvas& canvas) const
{
	canvas.FillPolygon({ m_vertex1, m_vertex2, m_vertex3 }, m_fillColor);
	canvas.DrawPolygon({ m_vertex1, m_vertex2, m_vertex3 }, m_outlineColor, m_outlineThickness);
}

bool CTriangle::ContainsPoint(const CPoint& point) const
{
	const double d1 = (point.GetX() - m_vertex2.GetX()) * (m_vertex1.GetY() - m_vertex2.GetY()) - (m_vertex1.GetX() - m_vertex2.GetX()) * (point.GetY() - m_vertex2.GetY());
	const double d2 = (point.GetX() - m_vertex3.GetX()) * (m_vertex2.GetY() - m_vertex3.GetY()) - (m_vertex2.GetX() - m_vertex3.GetX()) * (point.GetY() - m_vertex3.GetY());
	const double d3 = (point.GetX() - m_vertex1.GetX()) * (m_vertex3.GetY() - m_vertex1.GetY()) - (m_vertex3.GetX() - m_vertex1.GetX()) * (point.GetY() - m_vertex1.GetY());

	const bool hasNeg = (d1 < ZERO_INT) || (d2 < ZERO_INT) || (d3 < ZERO_INT);
	const bool hasPos = (d1 > ZERO_INT) || (d2 > ZERO_INT) || (d3 > ZERO_INT);

	return !(hasNeg && hasPos);
}

CRectD CTriangle::GetBounds() const
{
	const double left = std::min({ m_vertex1.GetX(), m_vertex2.GetX(), m_vertex3.GetX() });
	const double right = std::max({ m_vertex1.GetX(), m_vertex2.GetX(), m_vertex3.GetX() });
	const double top = std::min({ m_vertex1.GetY(), m_vertex2.GetY(), m_vertex3.GetY() });
	const double bottom = std::max({ m_vertex1.GetY(), m_vertex2.GetY(), m_vertex3.GetY() });
	return { left, top, right, bottom };
}

void CTriangle::Move(double dx, double dy)
{
	m_vertex1 = CPoint(m_vertex1.GetX() + dx, m_vertex1.GetY() + dy);
	m_vertex2 = CPoint(m_vertex2.GetX() + dx, m_vertex2.GetY() + dy);
	m_vertex3 = CPoint(m_vertex3.GetX() + dx, m_vertex3.GetY() + dy);
}

CPoint CTriangle::GetVertex1() const { return m_vertex1; }
CPoint CTriangle::GetVertex2() const { return m_vertex2; }
CPoint CTriangle::GetVertex3() const { return m_vertex3; }

void CTriangle::SetOutlineColor(uint32_t color) { m_outlineColor = color; }
void CTriangle::SetFillColor(uint32_t color) { m_fillColor = color; }
void CTriangle::SetOutlineThickness(double thickness) { m_outlineThickness = thickness; }

std::unique_ptr<IShape> CTriangle::CreateCopy() const
{
	auto copy = std::make_unique<CTriangle>(
		m_vertex1, m_vertex2, m_vertex3, m_outlineColor, m_fillColor);
	copy->SetOutlineThickness(m_outlineThickness);
	return copy;
}

void CTriangle::Accept(IShapeVisitor& visitor)
{
	visitor.Visit(*this);
}

void CTriangle::SaveToText(std::ostream& out) const
{
	out << TRIANGLE_STRING << ' '
		<< m_vertex1.GetX() << ' '
		<< m_vertex1.GetY() << ' '
		<< m_vertex2.GetX() << ' '
		<< m_vertex2.GetY() << ' '
		<< m_vertex3.GetX() << ' '
		<< m_vertex3.GetY() << ' '
		<< m_outlineColor << ' '
		<< m_fillColor << ' '
		<< m_outlineThickness << '\n';
}

void CTriangle::SaveToBinary(std::ostream& out) const
{
	uint8_t type = TYPE_TRIANGLE;
	out.write(reinterpret_cast<const char*>(&type), sizeof(type));

	double x1 = m_vertex1.GetX();
	double y1 = m_vertex1.GetY();
	double x2 = m_vertex2.GetX();
	double y2 = m_vertex2.GetY();
	double x3 = m_vertex3.GetX();
	double y3 = m_vertex3.GetY();

	out.write(reinterpret_cast<const char*>(&x1), sizeof(double));
	out.write(reinterpret_cast<const char*>(&y1), sizeof(double));
	out.write(reinterpret_cast<const char*>(&x2), sizeof(double));
	out.write(reinterpret_cast<const char*>(&y2), sizeof(double));
	out.write(reinterpret_cast<const char*>(&x3), sizeof(double));
	out.write(reinterpret_cast<const char*>(&y3), sizeof(double));

	out.write(reinterpret_cast<const char*>(&m_outlineColor), sizeof(m_outlineColor));
	out.write(reinterpret_cast<const char*>(&m_fillColor), sizeof(m_fillColor));
	out.write(reinterpret_cast<const char*>(&m_outlineThickness), sizeof(m_outlineThickness));
}
