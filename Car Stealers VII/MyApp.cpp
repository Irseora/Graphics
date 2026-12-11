// Rockstar if you're reading this pls don't sue

#include "MyApp.h"
#include "includes/SDL_GLDebugMessageCallback.h"
#include "includes/ObjParser.h"
#include "includes/GLUtils.hpp"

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
	if (context_flags & GL_CONTEXT_FLAG_DEBUG_BIT) {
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
	AttachShader( m_programID, GL_VERTEX_SHADER, "Shaders/Vert_PosNormTex.vert" );
	AttachShader( m_programID, GL_FRAGMENT_SHADER, "Shaders/Frag_LightingSkeleton.frag" );
	LinkProgram( m_programID );
}

void CMyApp::CleanShaders()
{
	glDeleteProgram( m_programID );
}

void CMyApp::InitGeometry()
{
	const std::initializer_list<VertexAttributeDescriptor> vertexAttribList =
	{
		{ 0, offsetof( Vertex, position ), 3, GL_FLOAT },
		{ 1, offsetof( Vertex, normal   ), 3, GL_FLOAT },
		{ 2, offsetof( Vertex, texcoord ), 2, GL_FLOAT },
	};

	// Quad: Road / Ketchup
	MeshObject<Vertex> quadMeshCPU;
	quadMeshCPU.vertexArray = 
	{
					// Position			       // Normal v.			       // Texture UV
		{ glm::vec3( -0.5, -0.5, 0 ),glm::vec3( 0.0, 1.0, 0.0 ), glm::vec2( 0.0, 0.0 ) },
		{ glm::vec3(  0.5, -0.5, 0 ),glm::vec3( 0.0, 1.0, 0.0 ), glm::vec2( 1.0, 0.0 ) },
		{ glm::vec3( -0.5,  0.5, 0 ),glm::vec3( 0.0, 1.0, 0.0 ), glm::vec2( 0.0, 1.0 ) },
		{ glm::vec3(  0.5,  0.5, 0 ),glm::vec3( 0.0, 1.0, 0.0 ), glm::vec2( 1.0, 1.0 ) }
	};
	quadMeshCPU.indexArray =
	{
		0, 1, 2,
		1, 3, 2
	};
	m_quadGPU = CreateGLObjectFromMesh( quadMeshCPU, vertexAttribList );

	// Police Car
	MeshObject<Vertex> policeMeshCPU = ObjParser::parse("Assets/police.obj");
	m_policeGPU = CreateGLObjectFromMesh(policeMeshCPU, vertexAttribList);

	// Cash
	MeshObject<Vertex> cashMeshCPU = ObjParser::parse("Assets/cash.obj");
	m_cashGPU = CreateGLObjectFromMesh(cashMeshCPU, vertexAttribList);
}

void CMyApp::CleanGeometry()
{
	CleanOGLObject(m_quadGPU);
	CleanOGLObject(m_policeGPU);
	CleanOGLObject(m_cashGPU);
}

void CMyApp::InitTextures()
{
	// ---------------------- SAMPLERS ----------------------

	// Linear
	glCreateSamplers( 1, &m_linearSamplerID );
	glSamplerParameteri( m_linearSamplerID, GL_TEXTURE_WRAP_S, GL_REPEAT );
	glSamplerParameteri( m_linearSamplerID, GL_TEXTURE_WRAP_T, GL_REPEAT );
	glSamplerParameteri( m_linearSamplerID, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR );
	glSamplerParameteri( m_linearSamplerID, GL_TEXTURE_MAG_FILTER, GL_LINEAR );

	// Nearest
	glCreateSamplers( 1, &m_nearestSamplerID );
	glSamplerParameteri( m_nearestSamplerID, GL_TEXTURE_WRAP_S, GL_REPEAT );
	glSamplerParameteri( m_nearestSamplerID, GL_TEXTURE_WRAP_T, GL_REPEAT );
	glSamplerParameteri( m_nearestSamplerID, GL_TEXTURE_MIN_FILTER, GL_NEAREST );
	glSamplerParameteri( m_nearestSamplerID, GL_TEXTURE_MAG_FILTER, GL_NEAREST );

	// ---------------------- TEXTURES ----------------------

	// Road
	ImageRGBA roadImage = ImageFromFile("Assets/road.png");
	glCreateTextures(GL_TEXTURE_2D, 1, &m_roadTextureID);
	glTextureStorage2D(m_roadTextureID, NumberOfMIPLevels(roadImage), GL_RGBA8, roadImage.width, roadImage.height);
	glTextureSubImage2D(m_roadTextureID, 0, 0, 0, roadImage.width, roadImage.height, GL_RGBA, GL_UNSIGNED_BYTE, roadImage.data());
	glGenerateTextureMipmap(m_roadTextureID);

	// Police
	ImageRGBA policeImage = ImageFromFile("Assets/police.png");
	glCreateTextures(GL_TEXTURE_2D, 1, &m_policeTextureID);
	glTextureStorage2D(m_policeTextureID, NumberOfMIPLevels(policeImage), GL_RGBA8, policeImage.width, policeImage.height);
	glTextureSubImage2D(m_policeTextureID, 0, 0, 0, policeImage.width, policeImage.height, GL_RGBA, GL_UNSIGNED_BYTE, policeImage.data());
	glGenerateTextureMipmap(m_policeTextureID);

	// Cash
	ImageRGBA cashImage = ImageFromFile("Assets/cash.jpg");
	glCreateTextures(GL_TEXTURE_2D, 1, &m_cashTextureID);
	glTextureStorage2D(m_cashTextureID, NumberOfMIPLevels(cashImage), GL_RGBA8, cashImage.width, cashImage.height);
	glTextureSubImage2D(m_cashTextureID, 0, 0, 0, cashImage.width, cashImage.height, GL_RGBA, GL_UNSIGNED_BYTE, cashImage.data());
	glGenerateTextureMipmap(m_cashTextureID);

	// Ketchup
	ImageRGBA ketchupImage = ImageFromFile("Assets/ketchup.png");
	glCreateTextures(GL_TEXTURE_2D, 1, &m_ketchupTextureID);
	glTextureStorage2D(m_ketchupTextureID, NumberOfMIPLevels(ketchupImage), GL_RGBA8, ketchupImage.width, ketchupImage.height);
	glTextureSubImage2D(m_ketchupTextureID, 0, 0, 0, ketchupImage.width, ketchupImage.height, GL_RGBA, GL_UNSIGNED_BYTE, ketchupImage.data());
	glGenerateTextureMipmap(m_ketchupTextureID);
}

void CMyApp::CleanTextures()
{
	glDeleteTextures(1, &m_roadTextureID);
	glDeleteTextures(1, &m_policeTextureID);
	glDeleteTextures(1, &m_cashTextureID);
	glDeleteTextures(1, &m_ketchupTextureID);

	glDeleteSamplers(1, &m_linearSamplerID);
	glDeleteSamplers(1, &m_nearestSamplerID);
}

bool CMyApp::Init()
{
	SetupDebugCallback();

	//test cash
	// m_stacks.push_back(CashStack{glm::vec3(0.0f, 0.3f, 0.0f), true});
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	// set the screen clearing color to blue-ish
	glClearColor(0.125f, 0.25f, 0.5f, 1.0f);

	InitShaders();
	InitGeometry();
	InitTextures();

	//
	// other initializations
	//

	glEnable(GL_CULL_FACE); // enable the culling of backwards facing polygons (from the point of view of the camera)
	glCullFace(GL_BACK);    // GL_BACK: backwards facing polygons, GL_FRONT: forwards facing polygons

	glEnable(GL_DEPTH_TEST); // enabling depth testing (obstruction)

	// camera
	m_camera.SetView(
		glm::vec3(0.0, 7.0, 7.0),   // the camera's position  - eye
		glm::vec3(0.0, 0.0, 0.0),   // the position that the camera is looking at  - at
		glm::vec3(0.0, 1.0, 0.0));  // the world's up direction  - up

	m_cameraManipulator.SetStateFromCamera();

	return true;
}

void CMyApp::Clean()
{
	CleanShaders();
	CleanGeometry();
	CleanTextures();
}

void CMyApp::Update( const SUpdateInfo& updateInfo )
{
	m_ElapsedTimeInSec = updateInfo.ElapsedTimeInSec;
	m_cameraManipulator.Update( updateInfo.DeltaTimeInSec );

	// ---------------------- WORLD TRANSFORMS ----------------------

	// Road
	m_roadWorldTransform = glm::translate(glm::vec3(0.0f, 0.0f, 0.0f))
		* glm::rotate(glm::half_pi<float>(), glm::vec3(-1.0f, 0.0f, 0.0f))
		* glm::scale(glm::vec3(10.0f));

	// Police Car
	float speed = glm::two_pi<float>() / 4.0f;
	float angle = m_ElapsedTimeInSec * speed;
	float radius = 4.0f;
	glm::vec3 carPosition(
		radius * glm::cos(angle),
		0.0f,
		radius * glm::sin(angle)
	);
	m_policePosition = carPosition;
	m_policeWorldTransform = glm::translate(carPosition)
		* glm::rotate(-angle, glm::vec3(0.0f, 1.0f, 0.0f))
		* glm::scale(glm::vec3(0.01f));

	// Police car light
	m_policeLightTimer += updateInfo.DeltaTimeInSec;
	while (m_policeLightTimer >= 0.75f)
	{
		m_policeLightTimer -= 0.75f;
		m_policeLightIsRed = !m_policeLightIsRed;
	}

	// Cash Stacks
	for (size_t i = 0; i < m_stacks.size(); i++)
	{
		if (m_stacks[i].active)
		{
			m_stacks[i].worldTransform = glm::translate(m_stacks[i].position)
				* glm::rotate(-angle, glm::vec3(0.0f, 0.1f, 0.0f))
				* glm::scale(glm::vec3(0.2f));
		}
	}
}

void CMyApp::SetCommonUniforms()
{
	// view and projection matrices
	glUniformMatrix4fv( ul("viewProj"), 1, GL_FALSE, glm::value_ptr( m_camera.GetViewProj() ) );
	glm::vec3 eyepos = m_camera.GetEye();
	glUniform3f( ul("eyepos"), eyepos.x, eyepos.y, eyepos.z);
}

void CMyApp::DrawObject(OGLObject& obj, const glm::mat4& world) {
	glUniformMatrix4fv( ul("world"), 1, GL_FALSE, glm::value_ptr(world));
	glUniformMatrix4fv( ul("worldInvTransp"), 1, GL_FALSE, glm::value_ptr(glm::transpose(glm::inverse(world))));
	glBindVertexArray(obj.vaoID);
	glDrawElements(GL_TRIANGLES, obj.count, GL_UNSIGNED_INT, nullptr);
}

void CMyApp::RenderRoad()
{
	// Set up texture uniform variables
	glUniform1i(ul("textureImage"), 0);

	// Is this cash?          No
	glUniform1i(ul("isCash"), 0);

	// Bind textures
	glBindTextureUnit(0, m_roadTextureID);
	glBindSampler(0, m_linearSamplerID);

	DrawObject(m_quadGPU, m_roadWorldTransform);
}

void CMyApp::RenderPolice()
{
	// Set up texture uniform variables
	glUniform1i(ul("textureImage"), 0);

	// Is this cash?          No
	glUniform1i(ul("isCash"), 0);

	// Bind textures
	glBindTextureUnit(0, m_policeTextureID);
	glBindSampler(0, m_linearSamplerID);

	DrawObject(m_policeGPU, m_policeWorldTransform);
}

void CMyApp::RenderCash()
{
	// Set up texture uniform variables
	glUniform1i(ul("textureImage"), 0);

	// Is this cash?          Yes
	glUniform1i(ul("isCash"), 1);

	// Bind textures
	glBindTextureUnit(0, m_cashTextureID);
	glBindSampler(0, m_linearSamplerID);

	for (size_t i = 0; i < m_stacks.size(); i++)
	{
		if (m_stacks[i].active)
		{
			DrawObject(m_cashGPU, m_stacks[i].worldTransform);
		}
	}

	// DrawObject(m_cashGPU, m_cashWorldTransform);
}

void CMyApp::Render()
{
	// clear the framebuffer (GL_COLOR_BUFFER_BIT)
	// ... and the depth buffer (GL_DEPTH_BUFFER_BIT)
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glUseProgram( m_programID );
	SetCommonUniforms();

	// Police light stuff
	glm::vec3 policeLightPosition = m_policePosition + glm::vec3(0.0f, 2.0f, 0.0f);
	glm::vec3 policeLa;
	glm::vec3 policeLd;
	glm::vec3 policeLs;

	if (m_policeLightIsRed)	//Red
	{
		policeLa = glm::vec3(0.1, 0.0, 0.0);
		policeLd = glm::vec3(1.0, 0.0, 0.0);
		policeLs = glm::vec3(1.0, 0.0, 0.0);
	}
	else // Blue
	{
		policeLa = glm::vec3(0.0, 0.0, 0.1);
		policeLd = glm::vec3(0.0, 0.0, 1.0);
		policeLs = glm::vec3(0.0, 0.0, 1.0);
	}

	glUniform3fv(ul("policeLightPosition"), 1, glm::value_ptr(policeLightPosition));
	glUniform3fv(ul("policeLightLa"), 1, glm::value_ptr(policeLa));
	glUniform3fv(ul("policeLightLd"), 1, glm::value_ptr(policeLd));
	glUniform3fv(ul("policeLightLs"), 1, glm::value_ptr(policeLs));

	// Pick-up light stuff
	if (m_pickedCashIndex >= 0 && m_stacks[m_pickedCashIndex].active)	// Cash picked
	{
		glUniform1i(ul("pickupLightActive"), 1);

		glm::vec3 pickupLightPosition = m_stacks[m_pickedCashIndex].position
										+ glm::vec3(0.0f, 0.3f, 0.0f);
		glUniform3fv(ul("pickupLightPosition"), 1, glm::value_ptr(pickupLightPosition));
	}
	else	// Cash not picked
	{
		glUniform1i(ul("pickupLightActive"), 0);
	}

	RenderRoad();
	RenderPolice();
	RenderCash();

	glUseProgram( 0 );				// Turn shader off
	glBindTextureUnit( 0, 0 );		// Break texture bindings
	glBindSampler( 0, 0 );			// Break sampler bindings
	glBindVertexArray( 0 );			// Break VAO binding
}

void CMyApp::RenderGUI()
{
	// ImGui::ShowDemoWindow();
	ImGui::Begin("Car Stealers VII");

	if (ImGui::Button("Generate Cash"))
	{
		GenerateCash();
	}

	if (ImGui::BeginListBox("Cash Stacks"))
	{
		for (size_t i = 0; i < m_stacks.size(); i++)
		{
			if (m_stacks[i].active)
			{
				std::string label = "Stack #" + std::to_string(i + 1);
				bool isSelected = (m_pickedCashIndex == i);

				if (ImGui::Selectable(label.c_str(), isSelected))
				{
					m_pickedCashIndex = i;
				}

				if (isSelected)
				{
					ImGui::SetItemDefaultFocus();
				}
			}
		}

		ImGui::EndListBox();
	}

	if (m_pickedCashIndex >= 0 && m_stacks[m_pickedCashIndex].active)
	{
		if (ImGui::Button("Pick Up"))
		{
			m_stacks[m_pickedCashIndex].active = false;
			m_lastPickedPos = m_stacks[m_pickedCashIndex].position;
			m_hasPickedCash = true;
			m_pickedCashIndex = -1;
		}
	}

	ImGui::End();
}

void CMyApp::GenerateCash()
{
	m_hasPickedCash = false;
	m_pickedCashIndex = -1;

	m_stacks.clear();
	m_stacks.reserve(10);

	for (int i = 0; i < 10; i++) 
	{
		float angleDegrees = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) * 360.0f;
		float angleRadians = glm::radians(angleDegrees);
		float radius = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) * 3.5f;

		glm::vec3 cashPosition(
			radius * glm::cos(angleRadians),
			0.3f,
			radius * glm::sin(angleRadians)
		);

		m_stacks.push_back(CashStack{ cashPosition, true });
	}
}

// https://wiki.libsdl.org/SDL3/SDL_KeyboardEvent
// https://wiki.libsdl.org/SDL3/SDL_Keysym
// https://wiki.libsdl.org/SDL3/SDL_Keycode
// https://wiki.libsdl.org/SDL3/SDL_Keymod

void CMyApp::KeyboardDown(const SDL_KeyboardEvent& key)
{	
	if ( !key.repeat ) // It was pressed for the first time
	{
		if ( key.key == SDLK_F5 && key.mod & SDL_KMOD_CTRL )
		{
			CleanShaders();
			InitShaders();
		}
		if ( key.key == SDLK_F1 )
		{
			GLint polygonModeFrontAndBack[ 2 ] = {};
			// https://registry.khronos.org/OpenGL-Refpages/gl4/html/glGet.xhtml
			glGetIntegerv( GL_POLYGON_MODE, polygonModeFrontAndBack ); // Query the current polygon mode! It gives separate modes for front and back.
			GLenum polygonMode = ( polygonModeFrontAndBack[ 0 ] != GL_FILL ? GL_FILL : GL_LINE ); // Let's toggle between FILL and LINE!
			// https://registry.khronos.org/OpenGL-Refpages/gl4/html/glPolygonMode.xhtml
			glPolygonMode( GL_FRONT_AND_BACK, polygonMode ); // Let's set the new one!
		}
	}
	m_cameraManipulator.KeyboardDown( key );
}

void CMyApp::KeyboardUp(const SDL_KeyboardEvent& key)
{
	m_cameraManipulator.KeyboardUp( key );
}

// https://wiki.libsdl.org/SDL3/SDL_MouseMotionEvent

void CMyApp::MouseMove(const SDL_MouseMotionEvent& mouse)
{
	m_cameraManipulator.MouseMove( mouse );
}

// https://wiki.libsdl.org/SDL3/SDL_MouseButtonEvent

void CMyApp::MouseDown(const SDL_MouseButtonEvent& mouse)
{
}

void CMyApp::MouseUp(const SDL_MouseButtonEvent& mouse)
{
}

// https://wiki.libsdl.org/SDL3/SDL_MouseWheelEvent

void CMyApp::MouseWheel(const SDL_MouseWheelEvent& wheel)
{
	m_cameraManipulator.MouseWheel( wheel );
}


// two new parameters for the resized window's width (_w) and height (_h)
void CMyApp::Resize(int _w, int _h)
{
	glViewport(0, 0, _w, _h);
	m_camera.SetAspect( static_cast<float>(_w) / _h );
}

// For handling other, more exotic events that haven't been handled yet
// https://wiki.libsdl.org/SDL3/SDL_Event

void CMyApp::OtherEvent( const SDL_Event& ev )
{

}