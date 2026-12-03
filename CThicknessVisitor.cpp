#include "CThicknessVisitor.h"
#include "CCircle.h"
#include "CCompositeShape.h"
#include "CRectangle.h"
#include "CTriangle.h"

void CThicknessVisitor::Visit(CTriangle& triangle)
{
	triangle.SetOutlineThickness(m_color);
}

void CThicknessVisitor::Visit(CRectangle& rectangle)
{
	rectangle.SetOutlineThickness(m_color);
}

void CThicknessVisitor::Visit(CCircle& circle)
{
	circle.SetOutlineThickness(m_color);
}

void CThicknessVisitor::Visit(CCompositeShape& composite)
{
	composite.SetOutlineThickness(m_color);
}
