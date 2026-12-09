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
#include "Camera.h"
#include "CameraManipulator.h"
#include "GLUtils.hpp"

struct SUpdateInfo
{
	float ElapsedTimeInSec = 0.0f; // Elapsed time since the start of the program
	float DeltaTimeInSec   = 0.0f; // Elapsed time since the last update
};

struct RobotState
{
	static const int ROBOT_STATE_STAND    = 0; // not moving,
	static const int ROBOT_STATE_ROTATING = 1; // rotating,
	static const int ROBOT_STATE_MOVING   = 2; // moving

	int state = ROBOT_STATE_STAND; 

	glm::vec3 position = glm::vec3(0, 0, 0);
	float rotation = 0;

	float movementSpeed = 20.0f;
	float rotationSpeed = 90.0f;

	glm::vec3 desiredPosition = glm::vec3(0, 0, 0);
	
	// leg only moves when the robot is not standing
	float legTime = 0.0f;
};

class CMyApp
{
public:
	CMyApp();
	~CMyApp();

	bool Init();
	void Clean();

	void Update(const SUpdateInfo&);
	void Render();
	void RenderGUI();

	void KeyboardDown(const SDL_KeyboardEvent&);
	void KeyboardUp(const SDL_KeyboardEvent&);
	void MouseMove(const SDL_MouseMotionEvent&);
	void MouseDown(const SDL_MouseButtonEvent&);
	void MouseUp(const SDL_MouseButtonEvent&);
	void MouseWheel(const SDL_MouseWheelEvent&);
	void Resize(int, int);

	void OtherEvent(const SDL_Event&);

protected:
	void SetupDebugCallback();

	//
	// Data variables
	//

	float m_ElapsedTimeInSec = 0.0f;

    // Robot
	float m_robotLeftArmUpperRot = 0.0;
	float m_robotLeftArmLowerRot = 0.0;
	float m_robotRightArmUpperRot = 0.0;
	float m_robotRightArmLowerRot = 0.0;

	float m_robotHeadUpDownRot = 0.0;
	float m_robotHeadLeftRightRot = 0.0;

	glm::mat4 m_robotTransform;
	glm::mat4 m_robotBaseTransform;
    glm::mat4 m_robotHeadTransform;
    glm::mat4 m_robotLeftArmUpperTransform;
    glm::mat4 m_robotLeftArmLowerTransform;
    glm::mat4 m_robotRightArmUpperTransform;
    glm::mat4 m_robotRightArmLowerTransform;
    glm::mat4 m_robotLeftLegTransform;
    glm::mat4 m_robotRightLegTransform;

	bool m_isTopCamera = false;

	// Picking

	glm::ivec2 m_PickedPixel = glm::ivec2( 0, 0 );
	bool m_IsPicking = false;
	bool m_IsCtrlDown = false;

	glm::uvec2 m_windowSize = glm::uvec2(0, 0);

	Ray CalculatePixelRay(glm::vec2 pickerPos) const;


	// Camera
	Camera m_camera;
	CameraManipulator m_cameraManipulator;

	//
	// OpenGL stuff
	// 

	const int SHADER_STATE_DEFAULT = 0;
	const int SHADER_STATE_ROBOT   = 1;
	const int SHADER_STATE_TABLE   = 2;

	const int SHADER_DEBUG_NONE = 0;
	const int SHADER_DEBUG_NORMALS = 1;
	const int SHADER_DEBUG_SHADING = 2;
	const int SHADER_DEBUG_DIFFUSE_TEXTURE = 3;
	const int SHADER_DEBUG_SHINE_TEXTURE = 4;

	int m_shaderDebugState = SHADER_DEBUG_NONE;

	// Variables needed for the shaders
	GLuint m_programID = 0; // program of the shaders

	// Light source - ...
	glm::vec4 m_lightPosition = glm::vec4(1, 2, 2, 0);

	glm::vec3 m_La = glm::vec3(0, 0, 0);
	glm::vec3 m_Ld = glm::vec3(1, 1, 1);
	glm::vec3 m_Ls = glm::vec3(1, 1, 1);


	glm::vec4 m_lightPosition2 = glm::vec4(0, 1, 0, 0);

	glm::vec3 m_La2 = glm::vec3(0, 0, 0);
	glm::vec3 m_Ld2 = glm::vec3(1, 0, 0);
	glm::vec3 m_Ls2 = glm::vec3(1, 0, 0);

	float m_lightConstantAttenuation = 1.0f;
	float m_lightLinearAttenuation = 0;
	float m_lightQuadraticAttenuation = 0;

	// ...  and material attributes
	glm::vec3 m_Ka = glm::vec3(1);
	glm::vec3 m_Kd = glm::vec3(1);
	glm::vec3 m_Ks = glm::vec3(1);

	float m_Shininess = 20.0f;

	// Initialization, and deletion of the shaders
	void InitShaders();
	void CleanShaders();

	// Variables related to geometry

	void SetCommonUniforms();
	void DrawObject(OGLObject& obj, const glm::mat4& world);
	void RenderTable();
	OGLObject m_cubeGPU = {};

	void CalculateRobotMovementData(glm::vec3 desiredPosition);
	void CalculateRobotPosition(float deltaTime);

	Ray CalculateRobotHeadRay() const;

	void RenderRobot();

	RobotState m_robotState;
	OGLObject m_robotHeadGPU = {};
	OGLObject m_robotTorsoGPU = {};
	OGLObject m_robotRightArmUpperGPU = {};
	OGLObject m_robotRightArmLowerGPU = {};
	OGLObject m_robotLeftArmUpperGPU = {};
	OGLObject m_robotLeftArmLowerGPU = {};
	OGLObject m_robotLegGPU = {};

	// Initialization and deletion of geometry
	void InitGeometry();
	void CleanGeometry();


	bool m_drawRobotGoal = false;
	float m_robotCubeGoalSize = 10.0f;

	// Texturing and its variables
	GLuint m_SamplerID = 0;

	GLuint m_woodTextureID = 0;
	GLuint m_robotTextureID = 0;
	GLuint m_shineTextureID = 0;

	void InitTextures();
	void CleanTextures();

	bool intersectTableTop( const Ray& ray, glm::vec3& result );
};