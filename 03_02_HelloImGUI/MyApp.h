#pragma once

// GLM
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/transform.hpp>

// GLEW
#include <GL/glew.h>

// SDL
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>

#include <vector>

struct SUpdateInfo
{
	float ElapsedTimeInSec = 0.0f; // Elapsed time since the start of the program
	float DeltaTimeInSec = 0.0f;   // Elapsed time since the last update
};

class CMyApp
{
public:
	CMyApp();
	~CMyApp();

	bool Init();
	void Clean();

	void Update(const SUpdateInfo &);
	void Render();
	void RenderGUI();

	void KeyboardDown(const SDL_KeyboardEvent &);
	void KeyboardUp(const SDL_KeyboardEvent &);
	void MouseMove(const SDL_MouseMotionEvent &);
	void MouseDown(const SDL_MouseButtonEvent &);
	void MouseUp(const SDL_MouseButtonEvent &);
	void MouseWheel(const SDL_MouseWheelEvent &);
	void Resize(int, int);

	void OtherEvent(const SDL_Event &);

protected:
	void SetupDebugCallback();

	//
	// Data variables
	//

	float m_ElapsedTimeInSec = 0.0f;

	bool m_AltGUI = false;

	glm::vec3 m_ClearColor = glm::vec3(0.0f, 0.0f, 0.0f);

	glm::vec2 m_MouseCoord = glm::vec2(0.0, 0.0);

	std::vector<glm::vec2> m_MouseCoords;
	std::vector<float> m_Times;

	bool m_CheckBox = true;

	bool m_Radio = true;
	int m_RadioState = 1;
};
