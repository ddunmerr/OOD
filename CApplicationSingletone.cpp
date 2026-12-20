#include "CApplicationSingletone.h"

CApplicationSingletone& CApplicationSingletone::Instance()
{
	static CApplicationSingletone instance;
	return instance;
}

void CApplicationSingletone::Run(const std::string& inputFile)
{
	std::ifstream inFile(inputFile);
	std::ofstream outFile(OUTPUT_FILE);
	if (!inFile.is_open() || !outFile.is_open())
	{
		std::cerr << ERROR_CANT_OPEN_FILES << std::endl;
		return;
	}
	m_controller = std::make_unique<CShapeController>(inFile, outFile);
	m_controller->Run();

	m_window.create(
		sf::VideoMode({ WIDTH, HEIGHT }),
		WINDOW_TITLE);

	m_canvas = std::make_unique<CCanvasAdapter>(m_window);
	m_history = std::make_unique<CMementoHistory>();

	m_selectionController = std::make_unique<CSelectionController>(*m_controller, *m_history);
	m_toolbar = std::make_unique<CToolbar>(*m_controller, *m_selectionController, *m_canvas, *m_history);

	m_history->SaveState(std::make_unique<CShapesMemento>(
		m_controller->GetShapes(), std::vector<size_t>{}));
	while (m_window.isOpen())
	{
		ProcessEvents();
		Render();
	}
}

void CApplicationSingletone::ProcessEvents()
{
	while (auto event = m_window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			m_window.close();
			continue;
		}

		if (auto* kp = event->getIf<sf::Event::KeyPressed>())
		{
			bool ctrl = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl)
				|| sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RControl);

			if (ctrl && kp->code == sf::Keyboard::Key::Z)
			{
				bool shift = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)
					|| sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift);

				auto memento = shift ? m_history->Redo() : m_history->Undo();

				if (memento)
				{
					m_controller->GetShapes() = memento->ExtractShapes();
					m_selectionController->SelectByIndices(memento->GetSelectedIndices());
				}
				continue;
			}

			if (ctrl && kp->code == sf::Keyboard::Key::S)
			{
				// Ctrl+S — сохранение в текст
				CShapeSavingContext context;
				context.SetStrategy(std::make_unique<CTextShapeSavingStrategy>());
				context.SaveToFile("scene.txt", m_controller->GetShapes());
				continue;
			}

			if (ctrl && kp->code == sf::Keyboard::Key::B)
			{
				// Ctrl+B — сохранение в бинарь
				CShapeSavingContext context;
				context.SetStrategy(std::make_unique<CBinaryShapeSavingStrategy>());
				context.SaveToFile("scene.bin", m_controller->GetShapes());
				continue;
			}

			if (ctrl && kp->code == sf::Keyboard::Key::O)
			{
				// Ctrl+O — загрузка из текста
				std::ifstream file("scene.txt");
				if (file.is_open())
				{
					CShapeSceneBuilder builder;
					CTextShapeLoadingTemplateMethod loader;
					loader.Load(file, builder);

					m_controller->GetShapes() = builder.Build();
					m_selectionController->ClearSelection();

					m_history->SaveState(std::make_unique<CShapesMemento>(
						m_controller->GetShapes(), std::vector<size_t>{}));
				}

				continue;
			}

			if (ctrl && kp->code == sf::Keyboard::Key::L)
			{
				// Ctrl+L — загрузка из бинаря
				std::ifstream file("scene.bin", std::ios::binary);
				if (file.is_open())
				{
					CShapeSceneBuilder builder;
					CBinaryShapeLoadingTemplateMethod loader;
					loader.Load(file, builder);

					m_controller->GetShapes() = builder.Build();
					m_selectionController->ClearSelection();

					m_history->SaveState(std::make_unique<CShapesMemento>(
						m_controller->GetShapes(), std::vector<size_t>{}));
				}

				continue;
			}
		}

		m_selectionController->HandleEvent(*event);
		m_toolbar->HandleEvent(*event);
	}
}

void CApplicationSingletone::Render()
{
	m_window.clear(sf::Color(BACKGROUND_COLOR_R, BACKGROUND_COLOR_G, BACKGROUND_COLOR_B));
	CShapeDrawer::DrawAll(m_controller->GetShapes(), *m_canvas);
	m_selectionController->DrawSelection(*m_canvas);
	m_toolbar->Draw(m_window);
	m_window.display();
}
