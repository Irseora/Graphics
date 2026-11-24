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
	AttachShader(m_programID, GL_VERTEX_SHADER, "Shaders/Vert_PosTex.vert");
	AttachShader(m_programID, GL_FRAGMENT_SHADER, "Shaders/Frag_PosTex.frag");
	LinkProgram(m_programID);
}

void CMyApp::CleanShaders()
{
	glDeleteProgram(m_programID);
}

void CMyApp::InitGeometry()
{
	// Pyramid

	MeshObject<VertexPosTex> pyramidMeshCPU;

	static constexpr float SQRT_2 = glm::root_two<float>();

	pyramidMeshCPU.vertexArray =
		{
			{glm::vec3(-1.0f, 0.0f, -1.0f), glm::vec2(0.0f, 0.0f)},
			{glm::vec3(1.0f, 0.0f, -1.0f), glm::vec2(1.0f, 0.0f)},
			{glm::vec3(-1.0f, 0.0f, 1.0f), glm::vec2(0.0f, 1.0f)},
			{glm::vec3(1.0f, 0.0f, 1.0f), glm::vec2(1.0f, 1.0f)},
			{glm::vec3(0.0f, SQRT_2, 0.0f), glm::vec2(0.5, 1.0f)},
			{glm::vec3(0.0f, SQRT_2, 0.0f), glm::vec2(0.5, 1.0f)},
			{glm::vec3(0.0f, SQRT_2, 0.0f), glm::vec2(0.5, 1.0f)},
			{glm::vec3(0.0f, SQRT_2, 0.0f), glm::vec2(0.5, 1.0f)},
			{glm::vec3(1.0f, 0.0f, -1.0f), glm::vec2(0.0f, 0.0f)},
			{glm::vec3(-1.0f, 0.0f, -1.0f), glm::vec2(1.0f, 0.0f)},
			{glm::vec3(-1.0f, 0.0f, -1.0f), glm::vec2(0.0f, 0.0f)},
			{glm::vec3(-1.0f, 0.0f, 1.0f), glm::vec2(1.0f, 0.0f)},
			{glm::vec3(-1.0f, 0.0f, 1.0f), glm::vec2(0.0f, 0.0f)},
			{glm::vec3(1.0f, 0.0f, 1.0f), glm::vec2(1.0f, 0.0f)},
			{glm::vec3(1.0f, 0.0f, 1.0f), glm::vec2(0.0f, 0.0f)},
			{glm::vec3(1.0f, 0.0f, -1.0f), glm::vec2(1.0f, 0.0f)}};

	pyramidMeshCPU.indexArray =
		{
			// triangle 1
			0, 1, 2,
			// triangle 2
			2, 1, 3,
			// triangle 3
			4, 8, 9,
			// triangle 4
			5, 10, 11,
			// triangle 5
			6, 12, 13,
			// triangle 6
			7, 14, 15};

	const std::initializer_list<VertexAttributeDescriptor> vertexAttribList =
		{
			{0, offsetof(VertexPosTex, position), 3, GL_FLOAT},
			{1, offsetof(VertexPosTex, texcoord), 2, GL_FLOAT},
	};

	m_pyramidGPU = CreateGLObjectFromMesh(pyramidMeshCPU, vertexAttribList);

	MeshObject<VertexPosTex> fenceMeshCPU;

	fenceMeshCPU.vertexArray =
		{
			{glm::vec3(-1.0f, 0.0f, 0.0f), glm::vec2(0.0f, 0.0f)}, // 0: bottom-left
			{glm::vec3(1.0f, 0.0f, 0.0f), glm::vec2(1.0f, 0.0f)},  // 1: bottom-right
			{glm::vec3(-1.0f, 2.0f, 0.0f), glm::vec2(0.0f, 1.0f)}, // 2: top-left
			{glm::vec3(1.0f, 2.0f, 0.0f), glm::vec2(1.0f, 1.0f)},  // 3: top-right
	};

	fenceMeshCPU.indexArray =
		{
			// Front face
			0, 1, 2,
			1, 3, 2,

			// Back face (so the fence is visible from behind)
			2, 1, 0,
			2, 3, 1};

	m_fenceGPU = CreateGLObjectFromMesh(fenceMeshCPU, vertexAttribList);
}

void CMyApp::CleanGeometry()
{
	CleanOGLObject(m_pyramidGPU);
	CleanOGLObject(m_fenceGPU);
}

void CMyApp::InitTextures()
{
	glCreateSamplers(1, &m_SamplerID);
	glSamplerParameteri(m_SamplerID, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glSamplerParameteri(m_SamplerID, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glSamplerParameteri(m_SamplerID, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glSamplerParameteri(m_SamplerID, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	// pyramid

	// diffuse texture
	ImageRGBA Image = ImageFromFile("Assets/yellowbrick.png");

	glCreateTextures(GL_TEXTURE_2D, 1, &m_TextureID);
	glTextureStorage2D(m_TextureID, NumberOfMIPLevels(Image), GL_RGBA8, Image.width, Image.height);
	glTextureSubImage2D(m_TextureID, 0, 0, 0, Image.width, Image.height, GL_RGBA, GL_UNSIGNED_BYTE, Image.data());

	glGenerateTextureMipmap(m_TextureID);

	// fence

	Image = ImageFromFile("Assets/fence.png");

	glCreateTextures(GL_TEXTURE_2D, 1, &m_fenceTextureID);
	glTextureStorage2D(m_fenceTextureID, NumberOfMIPLevels(Image), GL_RGBA8, Image.width, Image.height);
	glTextureSubImage2D(m_fenceTextureID, 0, 0, 0, Image.width, Image.height, GL_RGBA, GL_UNSIGNED_BYTE, Image.data());

	glGenerateTextureMipmap(m_fenceTextureID);
}

void CMyApp::CleanTextures()
{
	glDeleteTextures(1, &m_TextureID);
	glDeleteTextures(1, &m_fenceTextureID);
	glDeleteSamplers(1, &m_SamplerID);
}

bool CMyApp::Init()
{
	SetupDebugCallback();

	// set the screen clearing color to blue-ish
	glClearColor(0.125f, 0.25f, 0.5f, 1.0f);

	InitShaders();
	InitGeometry();
	InitTextures();

	//
	// other initializations
	//

	glEnable(GL_CULL_FACE); // enable the culling of backwards facing polygons (from the point of view of the camera)
	glCullFace(GL_BACK);	// GL_BACK: backwards facing polygons, GL_FRONT: forwards facing polygons

	glEnable(GL_DEPTH_TEST); // enabling depth testing (obstruction)

	// camera
	m_camera.SetView(
		glm::vec3(0.0, 0.0, 5.0),  // the camera's position  - eye
		glm::vec3(0.0, 0.0, 0.0),  // the position that the camera is looking at  - at
		glm::vec3(0.0, 1.0, 0.0)); // the world's up direction  - up

	m_cameraManipulator.SetStateFromCamera();

	return true;
}

void CMyApp::Clean()
{
	CleanShaders();
	CleanGeometry();
	CleanTextures();
}

void CMyApp::Update(const SUpdateInfo &updateInfo)
{
	m_ElapsedTimeInSec = updateInfo.ElapsedTimeInSec;
	m_cameraManipulator.Update(updateInfo.DeltaTimeInSec);

	m_pyramidWorldTransform = glm::identity<glm::mat4>();
}

void CMyApp::Render()
{
	// clear the framebuffer (GL_COLOR_BUFFER_BIT)
	// ... and the depth buffer (GL_DEPTH_BUFFER_BIT)
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// pyramid

	// turn the shader on
	glUseProgram(m_programID);

	// - Uniform parameters
	// view and the projection matrices
	glUniformMatrix4fv(ul("viewProj"), 1, GL_FALSE, glm::value_ptr(m_camera.GetViewProj()));

	glUniform1i(ul("textureImage"), 0);
	glBindSampler(0, m_SamplerID);

	glBindVertexArray(m_pyramidGPU.vaoID);												   // bind the VAO
	glBindTextureUnit(0, m_TextureID);													   // Binding the textures, separately for each one
	glUniformMatrix4fv(ul("world"), 1, GL_FALSE, glm::value_ptr(m_pyramidWorldTransform)); // Transformation matrices
	glUniform1i(ul("state"), 0);														   // state variable for the fragment shader
	glDrawElements(GL_TRIANGLES,														   // Start the drawing process
				   m_pyramidGPU.count,
				   GL_UNSIGNED_INT,
				   nullptr);

	glBindVertexArray(m_fenceGPU.vaoID);									// bind the VAO
	glm::mat4 fenceMat = glm::translate(glm::vec3(0, 0, 1));				// Binding the textures, separately for each one
	glUniformMatrix4fv(ul("world"), 1, GL_FALSE, glm::value_ptr(fenceMat)); // Transformation matrices
	glBindTextureUnit(0, m_fenceTextureID);									// Binding the textures, separately for each one
	glUniform1i(ul("state"), 1);											// state variable for the fragment shader
	glDrawElements(GL_TRIANGLES,											// Start the drawing process
				   m_fenceGPU.count,
				   GL_UNSIGNED_INT,
				   nullptr);

	// turn the shader off
	glUseProgram(0);

	// Break the binding of the textures, separately for each one
	glBindTextureUnit(0, 0);
	glBindSampler(0, 0);

	// break the binding to the VAO
	glBindVertexArray(0);
}

void CMyApp::RenderGUI()
{
	// ImGui::ShowDemoWindow();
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