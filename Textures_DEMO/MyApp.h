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
#include "includes/GLUtils.hpp"
#include "includes/Camera.h"
#include "includes/CameraManipulator.h"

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

	glm::mat4 m_pyramidWorldTransform;

	// Camera
	Camera m_camera;
	CameraManipulator m_cameraManipulator;

	//
	// OpenGL stuff
	//

	// Variables needed for the shaders
	GLuint m_programID = 0; // program of the shaders

	// Initialization, and deletion of the shaders
	void InitShaders();
	void CleanShaders();

	// Variables related to geometry

	OGLObject m_quadGPU = {};

	// Initialization and deletion of geometry
	void InitGeometry();
	void CleanGeometry();

	// Texturing and its variables

	bool m_textureDirty = false;
	bool m_generateMipMap = false;
	bool m_colorizeMipMaps = false;
	bool m_geometryDirty = false;

	bool m_nearest = false;

	bool m_linear = false;
	bool m_extend = false;

	GLenum m_wrapS = GL_REPEAT;
	GLenum m_wrapT = GL_REPEAT;

	GLuint m_SamplerID = 0;

	GLuint m_TextureID = 0;

	void InitTextures();
	void CleanTextures();
};
