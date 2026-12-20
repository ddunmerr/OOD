#pragma once
#include "IShapeSavingStrategy.h"

class CTextShapeSavingStrategy : public IShapeSavingStrategy
{
public:
	void Save(std::ostream& out,
		const std::vector<std::unique_ptr<IShape>>& shapes) override;

private:
	void WriteShape(std::ostream& out, const IShape& shape);
};
