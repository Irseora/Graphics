#include "MyApp.h"
#include "SDL_GLDebugMessageCallback.h"

#include <imgui.h>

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
		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_FALSE);
		glDebugMessageControl(GL_DONT_CARE, GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR, GL_DONT_CARE, 0, nullptr, GL_FALSE);
		glDebugMessageCallback(SDL_GLDebugMessageCallback, nullptr);
	}
}

void CMyApp::InitShaders()
{
	m_programID = glCreateProgram();
	AttachShader(m_programID, GL_VERTEX_SHADER, "Shaders/Vert_FullscreenNoBuffer.vert");
	AttachShader(m_programID, GL_FRAGMENT_SHADER, "Shaders/Frag_PosCol_Time.frag");
	LinkProgram(m_programID);
}

void CMyApp::CleanShaders()
{
	glDeleteProgram(m_programID);
}

bool CMyApp::Init()
{
	SetupDebugCallback();

	// set the screen clearing color to blue-ish
	glClearColor(0.125f, 0.25f, 0.5f, 1.0f);

	InitShaders();

	//
	// other initializations
	//

	glGenVertexArrays(1, &m_dummyVAO);
	glBindVertexArray(m_dummyVAO);

	glEnable(GL_CULL_FACE); // enable the culling of backwards facing polygons (from the point of view of the camera)
	glCullFace(GL_BACK);	// GL_BACK: backwards facing polygons, GL_FRONT: forwards facing polygons

	glEnable(GL_DEPTH_TEST); // enabling depth testing (obstruction)

	return true;
}

void CMyApp::Clean()
{
	CleanShaders();

	if (m_dummyVAO != 0)
	{
		glDeleteVertexArrays(1, &m_dummyVAO);
		m_dummyVAO = 0;
	}
}

void CMyApp::Update(const SUpdateInfo &updateInfo)
{
	m_ElapsedTimeInSec = updateInfo.ElapsedTimeInSec;

	m_matrix = glm::mat4(
		cos(m_alpha), -sin(m_alpha), 0, 0,
		sin(m_alpha), cos(m_alpha), 0, 0,
		0, 0, 1, 0,
		0, 0, 0, 1);

	m_matrix *= glm::mat4(
		1, 0, 0, m_trx,
		0, 1, 0, m_try,
		0, 0, 1, 0,
		0, 0, 0, 1);

	m_matrix *= glm::mat4(
		m_scale, 0, 0, 0,
		0, m_scale, 0, 0,
		0, 0, m_scale, 0,
		0, 0, 0, 1);
}

void CMyApp::Render()
{
	// clear the framebuffer (GL_COLOR_BUFFER_BIT)
	// ... and the depth buffer (GL_DEPTH_BUFFER_BIT)
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// turning the shader on
	glUseProgram(m_programID);
	glBindVertexArray(m_dummyVAO);

	// passing on the uniform, the program must be active!
	glUniform1f(glGetUniformLocation(m_programID, "ElapsedTimeInSec"), m_ElapsedTimeInSec);
	// you can get the location using the ul helper function, later on this will always be used this way
	// glUniform1f( ul( "ElapsedTimeInSec" ), m_ElapsedTimeInSec );

	// glUniform1f(glGetUniformLocation(m_programID, "trx"), m_trx);
	glUniformMatrix4fv(glGetUniformLocation(m_programID, "matrix"), 1, false, &m_matrix[0][0]);

	// drawing:  https://www.khronos.org/registry/OpenGL-Refpages/gl4/html/glDrawArrays.xhtml
	glDrawArrays(GL_TRIANGLES, // the type of the primitive, we will use:  GL_POINTS, GL_LINE_STRIP, GL_LINES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN, GL_TRIANGLES
				 0,			   // if we have an array, which stores the vertices of the drawable primitives, then from which vertex to start the drawing process - right now we don't have this array
							   // we are only using this to set the starting number of the gl_VertexID counter in the shader, which is zero now
				 12);		   // how many vertices to use to draw the primitives - now: gl_VertexID counter starts at 0 and goes up to 5, so the vertex shader will run 6 times in total

	glBindVertexArray(0);

	// turning off the shader
	glUseProgram(0);
}

void CMyApp::RenderGUI()
{
	// ImGui::ShowDemoWindow();

	if (ImGui::Begin("transformations"))
	{
		ImGui::SliderFloat("trx", &m_trx, -2.0f, 2.0f);
		ImGui::SliderFloat("try", &m_try, -2.0f, 2.0f);
		ImGui::SliderFloat("scale", &m_scale, -2.0f, 2.0f);
		ImGui::SliderAngle("alpha", &m_alpha);
	}

	ImGui::End();
}

// https://wiki.libsdl.org/SDL3/SDL_KeyboardEvent
// https://wiki.libsdl.org/SDL3/SDL_Keysym
// https://wiki.libsdl.org/SDL3/SDL_Keycode
// https://wiki.libsdl.org/SDL3/SDL_Keymod

void CMyApp::KeyboardDown(const SDL_KeyboardEvent &key)
{
}

void CMyApp::KeyboardUp(const SDL_KeyboardEvent &key)
{
}

// https://wiki.libsdl.org/SDL3/SDL_MouseMotionEvent

void CMyApp::MouseMove(const SDL_MouseMotionEvent &mouse)
{
}

// https://wiki.libsdl.org/SDL3/SDL_MouseButtonEvent

void CMyApp::MouseDown(const SDL_MouseButtonEvent &mouse)
{
}

void CMyApp::MouseUp(const SDL_MouseButtonEvent &mouse)
{
}

// https://wiki.libsdl.org/SDL3/SDL_MouseWheelEvent

void CMyApp::MouseWheel(const SDL_MouseWheelEvent &wheel)
{
}

// two new parameters for the resized window's width (_w) and height (_h)
void CMyApp::Resize(int _w, int _h)
{
	glViewport(0, 0, _w, _h);
}

// For handling other, more exotic events that haven't been handled yet
// https://wiki.libsdl.org/SDL3/SDL_Event

void CMyApp::OtherEvent(const SDL_Event &ev)
{
}
