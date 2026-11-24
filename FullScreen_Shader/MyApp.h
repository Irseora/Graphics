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

// Utils
#include "GLUtils.hpp"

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

	float m_trx = 0.2f;
	float m_try = 0.2f;
	float m_scale = 1.0f;
	float m_alpha = 0.0f;

	glm::mat4 m_matrix;

	//
	// OpenGL stuff
	//

	// variables needed for the shaders
	GLuint m_programID = 0; // program of the shaders
	GLuint m_dummyVAO = 0;	// Dummy VAO required for Core Profile draw calls

	// Initialization, and deletion of the shaders
	void InitShaders();
	void CleanShaders();
};