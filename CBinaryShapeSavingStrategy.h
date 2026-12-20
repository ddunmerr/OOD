#pragma once
#include "IShapeSavingStrategy.h"
#include <memory>
#include <ostream>
#include <vector>

class IShape;

class CBinaryShapeSavingStrategy : public IShapeSavingStrategy
{
public:
	void Save(std::ostream& out,
		const std::vector<std::unique_ptr<IShape>>& shapes) override;

private:
	void WriteShape(std::ostream& out, const IShape& shape);

	template <typename T>
	void WriteBinary(std::ostream& out, const T& value);

	void WritePoint(std::ostream& out, const CPoint& point);
};
