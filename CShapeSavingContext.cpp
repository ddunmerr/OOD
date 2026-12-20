#include "CShapeSavingContext.h"
#include <fstream>

void CShapeSavingContext::SetStrategy(std::unique_ptr<IShapeSavingStrategy> strategy)
{
	m_strategy = std::move(strategy);
}

void CShapeSavingContext::SaveToFile(const std::string& filename,
	const std::vector<std::unique_ptr<IShape>>& shapes)
{
	if (!m_strategy)
	{
		return;
	}

	std::ofstream file(filename, std::ios::binary);
	if (!file.is_open())
	{
		return;
	}

	m_strategy->Save(file, shapes);
}
