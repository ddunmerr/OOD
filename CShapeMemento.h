#pragma once
#include "IMemento.h"
#include <cstdint>

class CShapeMemento : public IMemento
{
public:
	CShapeMemento(double x, double y,
		uint32_t outlineColor,
		uint32_t fillColor,
		double outlineThickness)
		: m_x(x)
		, m_y(y)
		, m_outlineColor(outlineColor)
		, m_fillColor(fillColor)
		, m_outlineThickness(outlineThickness)
	{
	}

	double GetX() const { return m_x; }
	double GetY() const { return m_y; }
	uint32_t GetOutlineColor() const { return m_outlineColor; }
	uint32_t GetFillColor() const { return m_fillColor; }
	double GetOutlineThickness() const { return m_outlineThickness; }

private:
	double m_x;
	double m_y;
	uint32_t m_outlineColor;
	uint32_t m_fillColor;
	double m_outlineThickness;
};
