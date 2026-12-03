#pragma once
#include "IMemento.h"
#include <memory>
#include <vector>

class CCompositeMemento : public IMemento
{
public:
	using ChildrenMementos = std::vector<std::unique_ptr<IMemento>>;

	explicit CCompositeMemento(ChildrenMementos children)
		: m_children(std::move(children))
	{
	}

	const ChildrenMementos& GetChildren() const { return m_children; }

private:
	ChildrenMementos m_children;
};
