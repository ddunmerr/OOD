#pragma once
#include "IShape.h"
#include <iostream>

class IShapeSavingStrategy
{
public:
	virtual ~IShapeSavingStrategy() = default;
	virtual void Save(std::ostream& out,
		const std::vector<std::unique_ptr<IShape>>& shapes)
		= 0;
};
