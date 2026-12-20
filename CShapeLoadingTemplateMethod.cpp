#include "CShapeLoadingTemplateMethod.h"

void CShapeLoadingTemplateMethod::Load(std::istream& in, IShapeBuildingBuilder& builder)
{
	if (!ReadHeader(in))
	{
		return;
	}

	size_t count = GetShapeCount();
	for (size_t i = 0; i < count; ++i)
	{
		auto shape = ReadShape(in);
		if (shape)
		{
			builder.AddShape(std::move(shape));
		}
	}

	Finalize();
}
