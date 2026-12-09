#include "CShapeMemento.h"

double CShapeMemento::GetX() const
{
	return m_x;
}

double CShapeMemento::GetY() const
{
	return m_y;
}
uint32_t CShapeMemento::GetOutlineColor() const
{
	return m_outlineColor;
}
uint32_t CShapeMemento::GetFillColor() const
{
	return m_fillColor;
}
double CShapeMemento::GetOutlineThickness() const
{
	return m_outlineThickness;
}
