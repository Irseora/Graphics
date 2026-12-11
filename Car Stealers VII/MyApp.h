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
#include "Camera.h"
#include "CameraManipulator.h"

struct SUpdateInfo
{
	float ElapsedTimeInSec = 0.0f; // Elapsed time since the start of the program
	float DeltaTimeInSec   = 0.0f; // Elapsed time since the last update
};

struct CashStack
{
	glm::vec3 position{ 0.0f, 0.3f, 0.0f };
	bool active = true;
	glm::mat4 worldTransform{};
};

class CMyApp
{
public:
	CMyApp();
	~CMyApp();

	bool Init();
	void Clean();

	void Update( const SUpdateInfo& );
	void Render();
	void RenderGUI();

	void GenerateCash();

	void KeyboardDown(const SDL_KeyboardEvent&);
	void KeyboardUp(const SDL_KeyboardEvent&);
	void MouseMove(const SDL_MouseMotionEvent&);
	void MouseDown(const SDL_MouseButtonEvent&);
	void MouseUp(const SDL_MouseButtonEvent&);
	void MouseWheel(const SDL_MouseWheelEvent&);
	void Resize(int, int);

	void OtherEvent( const SDL_Event& );
protected:
	void SetupDebugCallback();

	//
	// Data variables
	//

	float m_ElapsedTimeInSec = 0.0f;

	// Cash pickup stuff
	int m_pickedCashIndex = -1;
	bool m_hasPickedCash = false;
	glm::vec3 m_lastPickedPos{ 0.0f, 0.0f, 0.0f };

	bool m_IsLampOn = true;

	// World transforms
	glm::mat4 m_roadWorldTransform;
	glm::mat4 m_policeWorldTransform;
	// glm::mat4 m_cashWorldTransform;
	glm::mat4 m_ketchupWorldTransform;

	// Camera
	Camera m_camera;
	CameraManipulator m_cameraManipulator;

	// Light sources

	// static constexpr glm::vec3 BUG_COLOR = glm::vec3( 0.53f, 1.0f, 0.3f );

	//
	// OpenGL stuff
	// 

	// Variables needed for the shaders
	GLuint m_programID = 0; // program of the shaders

	// Light source - ...
	// glm::vec4 m_lightPosition = glm::vec4( 0.0f, 1.0f, 0.0f, 0.0f );

	// glm::vec3 m_La = glm::vec3(0.0, 0.0, 0.0 );
	// glm::vec3 m_Ld = glm::vec3(1.0, 1.0, 1.0 );
	// glm::vec3 m_Ls = glm::vec3(1.0, 1.0, 1.0 );

	// float m_lightConstantAttenuation    = 1.0;
	// float m_lightLinearAttenuation      = 0.0;
	// float m_lightQuadraticAttenuation   = 0.0;

	// ...  and material attributes
	// glm::vec3 m_Ka = glm::vec3( 1.0 );
	// glm::vec3 m_Kd = glm::vec3( 1.0 );
	// glm::vec3 m_Ks = glm::vec3( 1.0 );

	// float m_Shininess = 20.0;

	// Initialization, and deletion of the shaders
	void InitShaders();
	void CleanShaders();

	// Variables related to geometry
	OGLObject m_quadGPU = {};
	OGLObject m_policeGPU = {};
	OGLObject m_cashGPU = {};
	OGLObject m_ketchupGPU = {};

	// Initialization and deletion of geometry
	void InitGeometry();
	void CleanGeometry();

	// Texturing and its variables
    GLuint m_linearSamplerID = 0;
	GLuint m_nearestSamplerID = 0;
	GLuint m_roadTextureID = 0;
	GLuint m_policeTextureID = 0;
	GLuint m_cashTextureID = 0;
	GLuint m_ketchupTextureID = 0;

	void SetCommonUniforms();

	void DrawObject(OGLObject& obj, const glm::mat4& world);
	void RenderRoad();
	void RenderPolice();
	void RenderCash();
	void RenderKetchup();

	void InitTextures();
	void CleanTextures();

	// For gameplay logic
	std::vector<CashStack> m_stacks;

	// Police car stuff
	glm::vec3 m_policePosition{ 0.0f, 0.0f, 0.0f };
	float m_policeLightTimer = 0.0f;
	bool m_policeLightIsRed = true;
};
