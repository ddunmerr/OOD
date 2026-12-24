#pragma once
#include "IShapeSavingStrategy.h"
#include <memory>
#include <ostream>
#include <vector>

class CBinaryShapeSavingStrategy : public IShapeSavingStrategy
{
public:
	void Save(std::ostream& out,
		const std::vector<std::unique_ptr<IShape>>& shapes) override;
};
