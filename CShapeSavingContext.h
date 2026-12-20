#pragma once
#include "IShapeSavingStrategy.h"
#include <memory>
#include <string>
#include <vector>

class CShapeSavingContext
{
public:
	void SetStrategy(std::unique_ptr<IShapeSavingStrategy> strategy);
	void SaveToFile(const std::string& filename,
		const std::vector<std::unique_ptr<IShape>>& shapes);

private:
	std::unique_ptr<IShapeSavingStrategy> m_strategy;
};
