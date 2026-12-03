#pragma once

class CTriangle;
class CRectangle;
class CCircle;
class CCompositeShape;

class IShapeVisitor
{
public:
	virtual ~IShapeVisitor() = default;
	virtual void Visit(CTriangle& triangle) = 0;
	virtual void Visit(CRectangle& rectangle) = 0;
	virtual void Visit(CCircle& circle) = 0;
	virtual void Visit(CCompositeShape& composite) = 0;
};
