#include "CSelectionController.h"
#include "CGroupCommand.h"
#include "CUngroupCommand.h"

CSelectionController::CSelectionController(CShapeController& shapeController, CMementoHistory& history)
	: m_shapeController(shapeController)
	, m_history(history)
{
}

void CSelectionController::HandleEvent(const sf::Event& event)
{
	if (auto* mp = event.getIf<sf::Event::MouseButtonPressed>())
	{
		HandleMouseButtonPressed(*mp);
	}
	else if (auto* kp = event.getIf<sf::Event::KeyPressed>())
	{
		HandleKeyPressed(*kp);
	}
}

void CSelectionController::HandleMouseButtonPressed(const sf::Event::MouseButtonPressed& mp)
{
	if (mp.button != sf::Mouse::Button::Left)
	{
		return;
	}

	if (mp.position.y < BAR_HEIGHT)
	{
		return;
	}

	sf::Vector2f pos(static_cast<float>(mp.position.x), static_cast<float>(mp.position.y));
	bool shift = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift);

	SelectShapeAt(CPoint(pos.x, pos.y), shift);
}

void CSelectionController::HandleKeyPressed(const sf::Event::KeyPressed& kp)
{
	bool ctrl = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RControl);

	if (ctrl && kp.code == sf::Keyboard::Key::G)
		GroupSelected();

	if (ctrl && kp.code == sf::Keyboard::Key::U)
		UngroupSelected();
}

void CSelectionController::DrawSelection(ICanvas& canvas) const
{
	for (const IShape* shape : m_selectedShapes)
	{
		const CRectD bounds = shape->GetBounds();
		const CPoint topLeft(bounds.left, bounds.top);
		const CPoint bottomRight(bounds.right, bounds.bottom);

		canvas.DrawRect(topLeft, bottomRight, SELECTION_FRAME_COLOR, 1.0);

		canvas.FillRect(CPoint(bounds.left - MARKER_HALF, bounds.top - MARKER_HALF),
			CPoint(bounds.left + MARKER_HALF, bounds.top + MARKER_HALF),
			SELECTION_MARKER_COLOR);
		canvas.FillRect(CPoint(bounds.right - MARKER_HALF, bounds.top - MARKER_HALF),
			CPoint(bounds.right + MARKER_HALF, bounds.top + MARKER_HALF),
			SELECTION_MARKER_COLOR);
		canvas.FillRect(CPoint(bounds.left - MARKER_HALF, bounds.bottom - MARKER_HALF),
			CPoint(bounds.left + MARKER_HALF, bounds.bottom + MARKER_HALF),
			SELECTION_MARKER_COLOR);
		canvas.FillRect(CPoint(bounds.right - MARKER_HALF, bounds.bottom - MARKER_HALF),
			CPoint(bounds.right + MARKER_HALF, bounds.bottom + MARKER_HALF),
			SELECTION_MARKER_COLOR);
	}
}

IShape* CSelectionController::FindTopmostShapeAt(CPoint point) const
{
	const auto& shapes = m_shapeController.GetShapes();
	auto it = std::find_if(shapes.rbegin(), shapes.rend(),
		[&point](const auto& shape) {
			return shape && shape->ContainsPoint(point);
		});

	return (it != shapes.rend()) ? it->get() : nullptr;
}

void CSelectionController::SelectShapeAt(CPoint point, bool shiftPressed)
{
	IShape* hit = FindTopmostShapeAt(point);

	if (!shiftPressed)
	{
		m_selectedShapes.clear();
	}

	if (hit == nullptr)
	{
		return;
	}

	auto it = std::find(m_selectedShapes.begin(), m_selectedShapes.end(), hit);
	if (shiftPressed && it != m_selectedShapes.end())
	{
		m_selectedShapes.erase(it);
	}
	else if (it == m_selectedShapes.end())
	{
		m_selectedShapes.push_back(hit);
	}
	m_history.UpdateSelection(GetSelectedIndices());
}

void CSelectionController::ClearSelection()
{
	m_selectedShapes.clear();
	m_history.UpdateSelection(GetSelectedIndices());
}

void CSelectionController::GroupSelected()
{
	RemoveInvalidSelection();

	if (m_selectedShapes.size() < MIN_SHAPES_FOR_GROUP)
	{
		return;
	}

	auto& shapes = m_shapeController.GetShapes();

	auto cmd = std::make_unique<CGroupCommand>(shapes, m_selectedShapes);
	cmd->Execute();
	m_history.SaveState(std::make_unique<CShapesMemento>(shapes, GetSelectedIndices()));

	m_selectedShapes.clear();

	if (!shapes.empty() && dynamic_cast<CCompositeShape*>(shapes.back().get()))
	{
		m_selectedShapes.push_back(shapes.back().get());
	}

	m_history.UpdateSelection(GetSelectedIndices());
}

void CSelectionController::UngroupSelected()
{
	RemoveInvalidSelection();

	if (m_selectedShapes.size() != SINGLE_SELECTED_SHAPE)
	{
		return;
	}

	IShape* selected = m_selectedShapes.front();
	if (!selected)
	{
		return;
	}

	auto* composite = dynamic_cast<CCompositeShape*>(selected);
	if (composite == nullptr)
	{
		return;
	}

	auto& shapes = m_shapeController.GetShapes();
	auto it = std::find_if(shapes.begin(), shapes.end(),
		[composite](const auto& shapePtr) {
			return shapePtr.get() == composite;
		});

	if (it == shapes.end())
	{
		return;
	}

	size_t index = std::distance(shapes.begin(), it);
	size_t childCount = composite->GetChildren().size();

	auto cmd = std::make_unique<CUngroupCommand>(shapes, index);
	cmd->Execute();
	m_history.SaveState(std::make_unique<CShapesMemento>(shapes, GetSelectedIndices()));

	m_selectedShapes.clear();

	for (size_t i = 0; i < childCount && index + i < shapes.size(); ++i)
	{
		if (shapes[index + i])
		{
			m_selectedShapes.push_back(shapes[index + i].get());
		}
	}

	m_history.UpdateSelection(GetSelectedIndices());
}

std::vector<std::unique_ptr<IShape>>& CSelectionController::GetShapes()
{
	return m_shapeController.GetShapes();
}

void CSelectionController::RemoveInvalidSelection()
{
	const auto& shapes = m_shapeController.GetShapes();
	m_selectedShapes.erase(
		std::remove_if(m_selectedShapes.begin(), m_selectedShapes.end(),
			[&shapes](IShape* s) {
				if (!s)
				{
					return true;
				}
				return std::find_if(shapes.begin(), shapes.end(),
						   [s](const std::unique_ptr<IShape>& up) {
							   return up.get() == s;
						   })
					== shapes.end();
			}),
		m_selectedShapes.end());
}

void CSelectionController::CleanupNullShapes()
{
	auto& shapes = m_shapeController.GetShapes();
	shapes.erase(
		std::remove_if(shapes.begin(), shapes.end(),
			[](const std::unique_ptr<IShape>& ptr) { return !ptr; }),
		shapes.end());
}

std::vector<size_t> CSelectionController::GetSelectedIndices() const
{
	const auto& shapes = m_shapeController.GetShapes();
	std::vector<size_t> indices;

	for (IShape* selected : m_selectedShapes)
	{
		for (size_t i = 0; i < shapes.size(); ++i)
		{
			if (shapes[i].get() == selected)
			{
				indices.push_back(i);
				break;
			}
		}
	}

	return indices;
}

void CSelectionController::SelectByIndices(const std::vector<size_t>& indices)
{
	const auto& shapes = m_shapeController.GetShapes();
	m_selectedShapes.clear();

	for (size_t i : indices)
	{
		if (i < shapes.size() && shapes[i])
		{
			m_selectedShapes.push_back(shapes[i].get());
		}
	}
}
