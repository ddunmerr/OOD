#include "CFillColorVisitor.h"
#include "CCircle.h"
#include "CCompositeShape.h"
#include "CRectangle.h"
#include "CTriangle.h"

void CFillColorVisitor::Visit(CTriangle& triangle)
{
	triangle.SetFillColor(m_color);
}

void CFillColorVisitor::Visit(CRectangle& rectangle)
{
	rectangle.SetFillColor(m_color);
}

void CFillColorVisitor::Visit(CCircle& circle)
{
	circle.SetFillColor(m_color);
}

void CFillColorVisitor::Visit(CCompositeShape& composite)
{
	composite.SetFillColor(m_color);
}
