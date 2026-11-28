#include "MyApp.h"
#include "includes/SDL_GLDebugMessageCallback.h"

#include <imgui.h>

CMyApp::CMyApp() : m_cameraManipulator(m_camera)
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
	AttachShader(m_programID, GL_VERTEX_SHADER, "Shaders/Vert_PosCol.vert");
	AttachShader(m_programID, GL_FRAGMENT_SHADER, "Shaders/Frag_PosCol.frag");
	LinkProgram(m_programID);
}

void CMyApp::CleanShaders()
{
	glDeleteProgram(m_programID);
}

void CMyApp::InitGeometry()
{
	MeshObject<VertexPosColor> meshCPU;

	// Cone params
	const int slices = 16;
	const float radius = 2.0f;
	const float height = 3.0f;

	meshCPU.vertexArray =
	{	// Position						// Color
		{glm::vec3(0.0, 0.0, height), 	glm::vec3(1.0, 1.0, 1.0)},	// Apex
		{glm::vec3(0.0, 0.0, 0.0), 		glm::vec3(0.0, 0.0, 0.0)}	// Base center
	};

	// Approximate circle base vertices
	for (int i = 0; i < slices; ++i)
	{
		float angle = (2.0 * glm::pi<float>() * i) / slices;
		float x = radius * std::cos(angle);
		float y = radius * std::sin(angle);

		glm::vec3 color = glm::vec3(
			0.5 + 0.5 * std::cos(angle),
			0.5 + 0.5 * std::sin(angle),
			0.5
		);

		meshCPU.vertexArray.push_back({glm::vec3(x, y, 0.0), color});
	}

	// Triangles
	for (int i = 0; i < slices; ++i)
	{
		int current = 2 + i;
		int next 	= 2 + ((i + 1) % slices);
		
		// Side face triangle
		meshCPU.indexArray.push_back(0);
		meshCPU.indexArray.push_back(current);
		meshCPU.indexArray.push_back(next);

		// Base triangle
		meshCPU.indexArray.push_back(1);
		meshCPU.indexArray.push_back(next);
		meshCPU.indexArray.push_back(current);
	}

	// create a new VBO
	glCreateBuffers(1, &vboID);

	// fill the VBO with data
	glNamedBufferData(vboID,											   // load data into the VBO
					  meshCPU.vertexArray.size() * sizeof(VertexPosColor), // this many bytes
					  meshCPU.vertexArray.data(),						   // reading from this memory address
					  GL_STATIC_DRAW);									   // we won't write to our VBO after this, and we will use the data in it for every drawing

	// create index buffer
	glCreateBuffers(1, &iboID);
	glNamedBufferData(iboID, meshCPU.indexArray.size() * sizeof(GLuint), meshCPU.indexArray.data(), GL_STATIC_DRAW);

	count = static_cast<GLsizei>(meshCPU.indexArray.size());

	// create 1 VAO
	glCreateVertexArrays(1, &vaoID);

	// set the VBO to the VAO at index 0
	glVertexArrayVertexBuffer(vaoID, 0, vboID, 0, sizeof(VertexPosColor));

	// set the attributes

	// attribute at index 0: position
	glEnableVertexArrayAttrib(vaoID, 0);						 // enable the attribute
	glVertexArrayAttribBinding(vaoID, 0, 0);					 // bind the attribute to the VBO indexed 0
	glVertexArrayAttribFormat(vaoID,							 // set the attributes for the VAO
							  0,								 // the attribute at index 0
							  3,								 // 3 components: (x, y, z)
							  GL_FLOAT,							 // data type
							  GL_FALSE,							 // are the data normalized
							  offsetof(VertexPosColor, position) // where does the attribute start within the area of sizeof(Vertex)
	);

	// attribute at index 1: color
	glEnableVertexArrayAttrib(vaoID, 1);
	glVertexArrayAttribBinding(vaoID, 1, 0);
	glVertexArrayAttribFormat(vaoID, 1, 3, GL_FLOAT, GL_FALSE, offsetof(VertexPosColor, color));

	// bind index buffer to VAO
	glVertexArrayElementBuffer(vaoID, iboID);
}

void CMyApp::CleanGeometry()
{
	glDeleteBuffers(1, &vboID);
	glDeleteBuffers(1, &iboID);
	glDeleteVertexArrays(1, &vaoID);
}

bool CMyApp::Init()
{
	SetupDebugCallback();

	// set the screen clearing color to blue-ish
	glClearColor(0.125f, 0.25f, 0.5f, 1.0f);

	InitShaders();
	InitGeometry();

	//
	// other initializations
	//

	glEnable(GL_CULL_FACE); // enable the culling of backwards facing polygons (from the point of view of the camera)
	glCullFace(GL_BACK);	// GL_BACK: backwards facing polygons, GL_FRONT: forwards facing polygons

	glEnable(GL_DEPTH_TEST); // enabling depth testing (obstruction)

	// camera
	m_camera.SetView(
		glm::vec3(30.0, 30.0, 30.0),  // the camera's position  - eye
		glm::vec3(0.0, 0.0, 0.0),  	  // the position that the camera is looking at  - at
		glm::vec3(0.0, 1.0, 0.0));    // the world's up direction  - up

	m_cameraManipulator.SetStateFromCamera();

	return true;
}

void CMyApp::Clean()
{
	CleanShaders();
	CleanGeometry();
}

void CMyApp::Update(const SUpdateInfo &updateInfo)
{
	m_ElapsedTimeInSec = updateInfo.ElapsedTimeInSec;
	m_cameraManipulator.Update(updateInfo.DeltaTimeInSec);

	// Transformation matrices
	/*
	 Examples for GLM transformation matrices:
	 glm::rotate<float>( angle, glm::vec3(x_axis, y_axis, z_axis) ) <- rotation around {xyz}_axis
	 glm::translate<float>( glm::vec3(translate_x, translate_y, translate_z) ) <- translation
	 glm::scale<float>( glm::vec3(s_x, s_y, s_z) ) <- scaling
	*/

	m_objectWorldTransform = glm::identity<glm::mat4>();

	// For the sine wave for the animation (I can't do math in my head)
	float min_scale = 0.5;
	float max_scale = 2.0;
	float midpoint = (max_scale + min_scale) / 2;
	float amplitude = (max_scale - min_scale) / 2;

	// Scaling animation
	float current_scale_Z = 1.0;
	float animation_period = 20.0;  // 10 + 10 (small -> big -> small)
	if (m_scaling_active)
	{
		m_scaling_timer += updateInfo.DeltaTimeInSec;
		float frequency = 2.0 * glm::pi<float>() / animation_period;
		current_scale_Z = midpoint - amplitude * std::cos(frequency * m_scaling_timer);
	}
	glm::mat4 scale_Z = glm::scale(glm::vec3(1.0, 1.0, current_scale_Z));

	// Trajectory of the movement
	float trajectory_radius = 7.0;
	float trajectory_period = 10.0;
	float trajectory_frequency = (2.0 * glm::pi<float>()) / trajectory_period;
	float trajectory_angle = trajectory_frequency * m_ElapsedTimeInSec;
	glm::mat4 trajectory = glm::translate(glm::vec3(
		0.0,
		trajectory_radius * std::cos(trajectory_angle),
		trajectory_radius * std::sin(trajectory_angle)
	));

	// World matrices for the 6 cones
	const int nr_cones = 6;
	const float formation_radius = 5.0;
	for (int i = 0; i < nr_cones; ++i)
	{
		float angle = i * (2.0 * glm::pi<float>() / nr_cones);	// 60 degrees
		glm::mat4 offset_from_center = glm::translate(glm::vec3(
			0.0, 
			formation_radius * std::cos(angle),
			formation_radius * std::sin(angle)
		));

		m_cone_worlds[i] = trajectory * offset_from_center * scale_Z;
	}
}

void CMyApp::Render()
{
	// clear the framebuffer (GL_COLOR_BUFFER_BIT)
	// ... and the depth buffer (GL_DEPTH_BUFFER_BIT)
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// turn the shader on
	glUseProgram(m_programID);
	// use model from vao
	glBindVertexArray(vaoID);

	// - Uniform parameters
	glUniformMatrix4fv(ul("viewProj"), 1, GL_FALSE, glm::value_ptr(m_camera.GetViewProj()));

	// Draw the 6 cones
	for (int i = 0; i < 6; ++i)
	{
		glUniformMatrix4fv(ul("world"), 1, GL_FALSE, glm::value_ptr(m_cone_worlds[i]));
		glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr);
	}

	// turn the shader off
	glUseProgram(0);

	// break the binding to the VAO
	glBindVertexArray(0);
}

void CMyApp::RenderGUI()
{
	if (ImGui::Begin("Scaling Animation"))
	{
		if (ImGui::Button("Start Animation"))
		{
			m_scaling_active = true;
			m_scaling_timer = 0.0;
		}
	}
	ImGui::End();
}

// https://wiki.libsdl.org/SDL3/SDL_KeyboardEvent
// https://wiki.libsdl.org/SDL3/SDL_Keysym
// https://wiki.libsdl.org/SDL3/SDL_Keycode
// https://wiki.libsdl.org/SDL3/SDL_Keymod

void CMyApp::KeyboardDown(const SDL_KeyboardEvent &key)
{
	if (!key.repeat) // It was pressed for the first time
	{
		if (key.key == SDLK_F5 && key.mod & SDL_KMOD_CTRL)
		{
			CleanShaders();
			InitShaders();
		}
		if (key.key == SDLK_F1)
		{
			GLint polygonModeFrontAndBack[2] = {};
			// https://registry.khronos.org/OpenGL-Refpages/gl4/html/glGet.xhtml
			glGetIntegerv(GL_POLYGON_MODE, polygonModeFrontAndBack);						  // Query the current polygon mode! It gives separate modes for front and back.
			GLenum polygonMode = (polygonModeFrontAndBack[0] != GL_FILL ? GL_FILL : GL_LINE); // Let's toggle between FILL and LINE!
			// https://registry.khronos.org/OpenGL-Refpages/gl4/html/glPolygonMode.xhtml
			glPolygonMode(GL_FRONT_AND_BACK, polygonMode); // Let's set the new one!
		}
	}
	m_cameraManipulator.KeyboardDown(key);
}

void CMyApp::KeyboardUp(const SDL_KeyboardEvent &key)
{
	m_cameraManipulator.KeyboardUp(key);
}

// https://wiki.libsdl.org/SDL3/SDL_MouseMotionEvent

void CMyApp::MouseMove(const SDL_MouseMotionEvent &mouse)
{
	m_cameraManipulator.MouseMove(mouse);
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
	m_cameraManipulator.MouseWheel(wheel);
}

// two new parameters for the resized window's width (_w) and height (_h)
void CMyApp::Resize(int _w, int _h)
{
	glViewport(0, 0, _w, _h);
	m_camera.SetAspect(static_cast<float>(_w) / _h);
}

// For handling other, more exotic events that haven't been handled yet
// https://wiki.libsdl.org/SDL3/SDL_Event

void CMyApp::OtherEvent(const SDL_Event &ev)
{
}