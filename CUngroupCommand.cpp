#include "CUngroupCommand.h"
#include <algorithm>

CUngroupCommand::CUngroupCommand(std::vector<std::unique_ptr<IShape>>& shapes, size_t compositeIndex)
	: m_shapes(shapes)
	, m_compositeIndex(compositeIndex)
{
}

void CUngroupCommand::Execute()
{
	// 1. Проверяем валидность индекса и типа
	if (m_compositeIndex >= m_shapes.size())
		return;

	auto* composite = dynamic_cast<CCompositeShape*>(m_shapes[m_compositeIndex].get());
	if (!composite)
		return;

	// 2. Забираем детей из композита (теперь это наши новые объекты)
	m_extractedChildren = composite->ReleaseChildren();

	// Если детей нет — ничего делать не нужно, просто выходим
	if (m_extractedChildren.empty())
		return;

	// 3. Удаляем сам композит из основного вектора
	m_shapes.erase(m_shapes.begin() + m_compositeIndex);

	// 4. Вставляем детей обратно.
	// ВАЖНО: Мы вставляем их ПОСЛЕДОВАТЕЛЬНО начиная с m_compositeIndex.
	// Каждый insert сдвигает следующие элементы вправо, поэтому следующий элемент
	// должен вставаться в тот же самый m_compositeIndex + i

	for (size_t i = 0; i < m_extractedChildren.size(); ++i)
	{
		// Вставляем фигуру на нужную позицию
		m_shapes.insert(m_shapes.begin() + m_compositeIndex + i, std::move(m_extractedChildren[i]));

		// Сохраняем индекс для Undo
		m_insertedIndices.push_back(m_compositeIndex + i);
	}

	// Очищаем временный массив, так как unique_ptr уже перемещены в m_shapes
	m_extractedChildren.clear();
}

void CUngroupCommand::Undo()
{
	// Для отмены нам нужно собрать всех детей обратно в композит

	// 1. Создаем новый композит
	auto newComposite = std::make_unique<CCompositeShape>();

	// 2. Собираем детей из m_shapes по сохраненным индексам.
	// ВАЖНО: Нужно удалять с КОНЦА (по убыванию), иначе индексы сдвинутся!
	std::sort(m_insertedIndices.rbegin(), m_insertedIndices.rend());

	for (size_t idx : m_insertedIndices)
	{
		if (idx < m_shapes.size() && m_shapes[idx])
		{
			// Извлекаем фигуру из общего списка...
			auto child = std::move(m_shapes[idx]);
			// ...и удаляем пустую ячейку из вектора
			m_shapes.erase(m_shapes.begin() + idx);

			// Добавляем в композит
			newComposite->Add(std::move(child));
		}
	}

	// 3. Вставляем композит на его исходное место
	// Так как мы удаляли элементы, индекс может быть больше размера, если мы удалили всё после него.
	// Поэтому используем min для безопасности.
	size_t insertPos = std::min(m_compositeIndex, m_shapes.size());
	m_shapes.insert(m_shapes.begin() + insertPos, std::move(newComposite));

	m_insertedIndices.clear();
}
