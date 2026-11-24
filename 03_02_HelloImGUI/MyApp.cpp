#include "MyApp.h"
#include "includes/SDL_GLDebugMessageCallback.h"

#include <iostream>
#include <imgui.h>

#include <vector>

CMyApp::CMyApp()
{
}

CMyApp::~CMyApp()
{
}

void CMyApp::SetupDebugCallback()
{
	// if the program is running in the debug context, allow and setup the debug callback function
	GLint context_flags;
	glGetIntegerv(GL_CONTEXT_FLAGS, &context_flags);
	if (context_flags & GL_CONTEXT_FLAG_DEBUG_BIT)
	{
		glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		glDebugMessageControl(GL_DONT_CARE, GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR, GL_DONT_CARE, 0, nullptr, GL_FALSE);
		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_FALSE);
		glDebugMessageCallback(SDL_GLDebugMessageCallback, nullptr);
	}
}

bool CMyApp::Init()
{
	SetupDebugCallback();

	// set the screen clearing color to blue-ish
	// glClearColor(0.125f, 0.25f, 0.5f, 1.0f);
	glClearColor(m_ClearColor.x, m_ClearColor.y, m_ClearColor.z, 1.0f);

	//
	// other initializations
	//

	glEnable(GL_CULL_FACE); // enable the culling of backwards facing polygons (from the point of view of the camera)
	glCullFace(GL_BACK);	// GL_BACK: backwards facing polygons, GL_FRONT: forwards facing polygons

	glEnable(GL_DEPTH_TEST); // enabling depth testing (obstruction)

	return true;
}

void CMyApp::Clean()
{
}

void CMyApp::Update(const SUpdateInfo &updateInfo)
{
	m_ElapsedTimeInSec = updateInfo.ElapsedTimeInSec;
}

void CMyApp::Render()
{
	glClearColor(m_ClearColor.x, m_ClearColor.y, m_ClearColor.z, 1.0);

	// clear the framebuffer (GL_COLOR_BUFFER_BIT)
	// ... and the depth buffer (GL_DEPTH_BUFFER_BIT)
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void CMyApp::RenderGUI()
{
	// ImGui::ShowDemoWindow();

	if (ImGui::Begin("My Window"))
	{
		// if (ImGui::Button("Buttton1"))
		// {
		// 	// glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
		// 	std::cout << "Pressed 1!" << std::endl;
		// }
		// if (ImGui::Button("Button2"))
		// {
		// 	std::cout << "Pressed 2!" << std::endl;
		// }
		// if (ImGui::Button("Light"))
		// {
		// 	m_ClearColor = glm::vec3(1.0, 1.0, 1.0);
		// }
		// if (ImGui::Button("Dark"))
		// {
		// 	m_ClearColor = glm::vec3(0.0, 0.0, 0.0);
		// }

		// In-class assignment:
		// Create 3 buttons
		// - increase light = make bg brighter by 0.1
		// - decrease light = make bg darker by 0.1
		// - reset light = set bg black
		// m_ClearColor.x += 0.1

		ImGui::Text("Increase Light");
		if (ImGui::Button("apply##1"))
		{
			// m_ClearColor.x += 0.1;
			// m_ClearColor.y += 0.1;
			// m_ClearColor.z += 0.1;
			m_ClearColor += glm::vec3(0.1, 0.1, 0.1);
		}

		ImGui::Text("Decrease Light");
		if (ImGui::Button("apply##2"))
		{
			m_ClearColor -= glm::vec3(0.1, 0.1, 0.1);
		}

		if (ImGui::Button("Reset"))
			m_ClearColor = glm::vec3(0.0, 0.0, 0.0);

		// ImGui::Text("Light Level: %0.2f", m_ClearColor.x);
		std::string displayText = "My light level has " + std::to_string(m_ClearColor.x) + " value";
		ImGui::Text(displayText.c_str());

		// if pointed to the first element imgui can decode the array
		// ImGui::SliderFloat3("Clear Color", &m_ClearColor.x, 0.0, 1.0);

		glm::vec3 cl = m_ClearColor;
		// if pointed to the first element imgui can decode the array
		ImGui::SliderFloat3("Clear Color - Field", &m_ClearColor.x, 0.0, 1.0);
		ImGui::SliderFloat3("Clear Color - Stack", &cl.x, 0.0, 0.1);
		m_ClearColor = cl;

		ImGui::ColorEdit3("Select Color", &m_ClearColor.x);

		if (ImGui::BeginListBox("ListBox"))
		{
			for (size_t i = 0; i < m_Times.size(); i++)
			{
				// when i press Q a new line of text gets displayed here w/ mouse coord x, y + captured time
				std::string displayText = "Mouse: (" + std::to_string(m_MouseCoords[i].x) + ", " +
										  std::to_string(m_MouseCoords[i].y) + "), at time " +
										  std::to_string(m_Times[i]);
				// ImGui::Text("Mouse: %f, %f at time %0.2f", m_MouseCoord.x, m_MouseCoord.y, m_ElapsedTimeInSec);
				ImGui::Text(displayText.c_str());
			}
		}

		ImGui::EndListBox();

		// Add a clear button, which clears listbox items
		// #include <vector>
		if (ImGui::Button("Clear Listbox"))
		{
			m_Times.clear();
			m_MouseCoords.clear();
		}

		ImGui::Checkbox("checkbox", &m_CheckBox); // requires a pointer to a bool

		// if (ImGui::RadioButton("radio", m_Radio))
		// {
		// 	std::cout << "radio" << std::endl;
		// }
		// ImGui::RadioButton("radio1", true); // requires just a bool
		// ImGui::RadioButton("radio2", false);

		if (ImGui::RadioButton("radio1", m_RadioState == 1))
		{
			m_RadioState = 1;
		}
		if (ImGui::RadioButton("radio2", m_RadioState == 2))
		{
			m_RadioState = 2;
		}
		if (ImGui::RadioButton("radio3", m_RadioState == 3))
		{
			m_RadioState = 3;
		}
	}

	ImGui::End();
}

// https://wiki.libsdl.org/SDL2/SDL_KeyboardEvent
// https://wiki.libsdl.org/SDL2/SDL_Keysym
// https://wiki.libsdl.org/SDL2/SDL_Keycode
// https://wiki.libsdl.org/SDL2/SDL_Keymod

void CMyApp::KeyboardDown(const SDL_KeyboardEvent &key)
{
}

void CMyApp::KeyboardUp(const SDL_KeyboardEvent &key)
{
	if (key.key == SDLK_Q)
	{
		std::cout << "Q " << m_ElapsedTimeInSec << std::endl;
		m_MouseCoords.push_back(m_MouseCoord);
		m_Times.push_back(m_ElapsedTimeInSec);
	}
}

// https://wiki.libsdl.org/SDL2/SDL_MouseMotionEvent

void CMyApp::MouseMove(const SDL_MouseMotionEvent &mouse)
{
	m_MouseCoord.x = mouse.x;
	m_MouseCoord.y = mouse.y;

	// std::cout << m_MouseCoord.x << " " << m_MouseCoord.y << std::endl;
}

// https://wiki.libsdl.org/SDL2/SDL_MouseButtonEvent

void CMyApp::MouseDown(const SDL_MouseButtonEvent &mouse)
{
}

void CMyApp::MouseUp(const SDL_MouseButtonEvent &mouse)
{
}

// https://wiki.libsdl.org/SDL2/SDL_MouseWheelEvent

void CMyApp::MouseWheel(const SDL_MouseWheelEvent &wheel)
{
}

// two new parameters for the resized window's width (_w) and height (_h)
void CMyApp::Resize(int _w, int _h)
{
	glViewport(0, 0, _w, _h);
}

// For handling other, more exotic events that haven't been handled yet
// https://wiki.libsdl.org/SDL2/SDL_Event

void CMyApp::OtherEvent(const SDL_Event &ev)
{
}