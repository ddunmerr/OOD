#include "CCircle.h"

CCircle::CCircle(const CPoint& center, double radius,
	uint32_t outlineColor, uint32_t fillColor, double outlineThickness)
	: m_center(center)
	, m_radius(radius)
	, m_outlineColor(outlineColor)
	, m_fillColor(fillColor)
	, m_outlineThickness(outlineThickness)
{
}

double CCircle::GetArea() const
{
	return std::numbers::pi * m_radius * m_radius;
}

double CCircle::GetPerimeter() const
{
	return TWO_DOUBLE * std::numbers::pi * m_radius;
}

std::string CCircle::ToString() const
{
	CShapeFormatter formatter;
	return formatter.FormatShape(CIRCLE_STRING, *this);
}

void CCircle::Draw(ICanvas& canvas) const
{
	canvas.FillCircle(m_center, m_radius, m_fillColor);
	canvas.DrawCircle(m_center, m_radius, m_outlineColor, m_outlineThickness);
}

bool CCircle::ContainsPoint(const CPoint& point) const
{
	const double dx = point.GetX() - m_center.GetX();
	const double dy = point.GetY() - m_center.GetY();
	return (dx * dx + dy * dy) <= (m_radius * m_radius);
}

CRectD CCircle::GetBounds() const
{
	return { m_center.GetX() - m_radius, m_center.GetY() - m_radius,
		m_center.GetX() + m_radius, m_center.GetY() + m_radius };
}

void CCircle::Move(double dx, double dy)
{
	m_center = CPoint(m_center.GetX() + dx, m_center.GetY() + dy);
}

uint32_t CCircle::GetOutlineColor() const { return m_outlineColor; }
uint32_t CCircle::GetFillColor() const { return m_fillColor; }
CPoint CCircle::GetCenter() const { return m_center; }
double CCircle::GetRadius() const { return m_radius; }
double CCircle::GetOutlineThickness() const
{
	return m_outlineThickness;
}

void CCircle::SetOutlineColor(uint32_t color) { m_outlineColor = color; }
void CCircle::SetFillColor(uint32_t color) { m_fillColor = color; }
void CCircle::SetOutlineThickness(double thickness) { m_outlineThickness = thickness; }

std::unique_ptr<IShape> CCircle::CreateCopy() const
{
	auto copy = std::make_unique<CCircle>(
		m_center, m_radius, m_outlineColor, m_fillColor, m_outlineThickness);
	return copy;
}

void CCircle::Accept(IShapeVisitor& visitor)
{
	visitor.Visit(*this);
}

void CCircle::SaveToBinary(std::ostream& out) const
{
	uint8_t type = TYPE_CIRCLE;
	out.write(reinterpret_cast<const char*>(&type), sizeof(type));

	double x = m_center.GetX();
	double y = m_center.GetY();

	out.write(reinterpret_cast<const char*>(&x), sizeof(double));
	out.write(reinterpret_cast<const char*>(&y), sizeof(double));
	out.write(reinterpret_cast<const char*>(&m_radius), sizeof(m_radius));

	out.write(reinterpret_cast<const char*>(&m_outlineColor), sizeof(m_outlineColor));
	out.write(reinterpret_cast<const char*>(&m_fillColor), sizeof(m_fillColor));
	out.write(reinterpret_cast<const char*>(&m_outlineThickness), sizeof(m_outlineThickness));
}

void CCircle::SaveToText(std::ostream& out) const
{
	out << CIRCLE_STRING << ' '
		<< m_center.GetX() << ' '
		<< m_center.GetY() << ' '
		<< m_radius << ' '
		<< m_outlineColor << ' '
		<< m_fillColor << ' '
		<< m_outlineThickness << '\n';
}
