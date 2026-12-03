#include "COutlineColorVisitor.h"
#include "CCircle.h"
#include "CCompositeShape.h"
#include "CRectangle.h"
#include "CTriangle.h"

void COutlineColorVisitor::Visit(CTriangle& triangle)
{
	triangle.SetOutlineColor(m_color);
}

void COutlineColorVisitor::Visit(CRectangle& rectangle)
{
	rectangle.SetOutlineColor(m_color);
}

void COutlineColorVisitor::Visit(CCircle& circle)
{
	circle.SetOutlineColor(m_color);
}

void COutlineColorVisitor::Visit(CCompositeShape& composite)
{
	composite.SetOutlineColor(m_color);
}
