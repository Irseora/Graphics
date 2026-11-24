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
	AttachShader( m_programID, GL_VERTEX_SHADER, "Shaders/Vert_PosCol_NoTransform.vert" );
	AttachShader( m_programID, GL_FRAGMENT_SHADER, "Shaders/Frag_PosCol.frag" );
	LinkProgram( m_programID );
}

void CMyApp::CleanShaders()
{
	glDeleteProgram( m_programID );
}

void CMyApp::InitGeometry()
{
	MeshObject<VertexPosColor> meshCPU;

	meshCPU.vertexArray = 
	{
		// Triangle 1 - Red
		{glm::vec3(-0.5f, -0.5f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f)},
		{glm::vec3(0.5f, -0.5f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f)},
		{glm::vec3(-0.5f,  0.5f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f)},

		// Triangle 2 - Green
		{glm::vec3(-0.5f,  0.5f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)},
		{glm::vec3(0.5f, -0.5f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)},
		{glm::vec3(0.5f,  0.5f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)},

		// Triangle 3 - Blue
		{glm::vec3(-0.5f,  0.5f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)},
		{glm::vec3(0.5f,  0.5f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)},
		{glm::vec3(0.0f,  1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)},

		// Triangle 4 - Magenta
		{glm::vec3(-0.5f,  0.5f, 0.0f), glm::vec3(1.0f, 0.0f, 1.0f)},
		{glm::vec3(-1.0f,  0.0f, 0.0f), glm::vec3(1.0f, 0.0f, 1.0f)},
		{glm::vec3(-0.5f, -0.5f, 0.0f), glm::vec3(1.0f, 0.0f, 1.0f)},

		// Triangle 5 - Cyan
		{glm::vec3(-0.5f, -0.5f, 0.0f), glm::vec3(0.0f, 1.0f, 1.0f)},
		{glm::vec3(0.0f, -1.0f, 0.0f), glm::vec3(0.0f, 1.0f, 1.0f)},
		{glm::vec3(0.5f, -0.5f, 0.0f), glm::vec3(0.0f, 1.0f, 1.0f)},

		// Triangle 6 - Yellow
		{glm::vec3(0.5f, -0.5f, 0.0f), glm::vec3(1.0f, 1.0f, 0.0f)},
		{glm::vec3(1.0f,  0.0f, 0.0f), glm::vec3(1.0f, 1.0f, 0.0f)},
		{glm::vec3(0.5f,  0.5f, 0.0f), glm::vec3(1.0f, 1.0f, 0.0f)}
	};
	
	meshCPU.vertexArray = {
		{ glm::vec3(-1, -1, 0), glm::vec3(1, 0, 0) },
		{ glm::vec3(1, -1, 0), glm::vec3(0, 1, 0) },
		{ glm::vec3(-1,  1, 0), glm::vec3(0, 0, 1) },
		{ glm::vec3(1,  1, 0), glm::vec3(1, 1, 1) }

		//{ glm::vec3(-1,  1, 0), glm::vec3(0, 0, 1) },
		//{ glm::vec3(1, -1, 0), glm::vec3(0, 1, 0) },
		//{ glm::vec3(1,  1, 0), glm::vec3(1, 1, 1) }
	};

	meshCPU.indexArray = {
		0,1,2,
		2,1,3
	};


	// create 1 new VBO
	glCreateBuffers(1, &vboID);

	// fill the VBO with data
	glNamedBufferData(vboID,	// load data into the VBO
						meshCPU.vertexArray.size() * sizeof(VertexPosColor),	// this many bytes
						meshCPU.vertexArray.data(),	// reading from this memory address
						GL_STATIC_DRAW);	// we won't write to our VBO after this, and we will use the data in it for every drawing
	
	glCreateBuffers(1, &iboID);
	glNamedBufferData(
		iboID,
		meshCPU.indexArray.size() * sizeof(GLuint),
		meshCPU.indexArray.data(),
		GL_STATIC_DRAW
	);

	//count = static_cast<GLsizei>( meshCPU.vertexArray.size() );
	count = static_cast<GLsizei>(meshCPU.indexArray.size());


	// create 1 VAO
	glCreateVertexArrays(1, &vaoID);
	glVertexArrayElementBuffer(vaoID, iboID);


	// set the VBO to the VAO at index 0
	glVertexArrayVertexBuffer( vaoID, 0, vboID, 0, sizeof( VertexPosColor ) );


	// set the attributes
	
	// attribute at index 0: position
	glEnableVertexArrayAttrib( vaoID, 0 );		// enable the attribute
	glVertexArrayAttribBinding( vaoID, 0, 0 );	// bind the attribute to the VBO indexed 0
	glVertexArrayAttribFormat( vaoID,			// set the attributes for the VAO
								0,			// the attribute at index 0
								3,			// 3 components: (x, y, z)
								GL_FLOAT,	// data type
								GL_FALSE,	// are the data normalized
								offsetof( VertexPosColor, position ) // where does the attribute start within the area of sizeof(Vertex)
	);

	// attribute at index 1: color
	glEnableVertexArrayAttrib( vaoID, 1 );
	glVertexArrayAttribBinding( vaoID, 1, 0 );
	glVertexArrayAttribFormat( vaoID, 1, 3, GL_FLOAT, GL_FALSE, offsetof( VertexPosColor, color ) );
}

void CMyApp::CleanGeometry()
{
	glDeleteBuffers(1,      &vboID);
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

	//glEnable(GL_CULL_FACE); // enable the culling of backwards facing polygons (from the point of view of the camera)
	//glCullFace(GL_BACK);    // GL_BACK: backwards facing polygons, GL_FRONT: forwards facing polygons

	glEnable(GL_DEPTH_TEST); // enabling depth testing (obstruction)

	return true;
}

void CMyApp::Clean()
{
	CleanShaders();
	CleanGeometry();
}

void CMyApp::Update( const SUpdateInfo& updateInfo )
{
	m_ElapsedTimeInSec = updateInfo.ElapsedTimeInSec;
}

void CMyApp::Render()
{
	// clear the framebuffer (GL_COLOR_BUFFER_BIT)
	// ... and the depth buffer (GL_DEPTH_BUFFER_BIT)
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// bind the VAO
	glBindVertexArray( vaoID );

	// turn the shader on
	glUseProgram( m_programID );

	// drawing:  https://www.khronos.org/registry/OpenGL-Refpages/gl4/html/glDrawArrays.xhtml
	//glDrawArrays( GL_TRIANGLES,		// the type of the primitive, we will use:  GL_POINTS, GL_LINE_STRIP, GL_LINES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN, GL_TRIANGLES
	//				0,				// which vertex is the first
	//				count );		// how many vertices should be used to draw the primitives

	glm::mat4 view = glm::lookAt(glm::vec3(sin(m_ElapsedTimeInSec), 0, cos(m_ElapsedTimeInSec)) * 2.0f, glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
	glm::mat4 projection = glm::perspective(glm::radians(70.f), windowDims.x / windowDims.y, 0.0001f, 99999.f);

	glm::mat4 VP = projection * view;

	glUniformMatrix4fv(ul("VP"), 1, GL_FALSE, &VP[0][0]);

	glDrawElements(
		GL_TRIANGLES,
		count,
		GL_UNSIGNED_INT,
		nullptr
	);

	// turn the shader off
	glUseProgram( 0 );

	// break the binding to the VAO
	glBindVertexArray( 0 );
}

void CMyApp::RenderGUI()
{
	// ImGui::ShowDemoWindow();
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
}

void CMyApp::KeyboardUp(const SDL_KeyboardEvent& key)
{
}

// https://wiki.libsdl.org/SDL3/SDL_MouseMotionEvent

void CMyApp::MouseMove(const SDL_MouseMotionEvent& mouse)
{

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
}


// two new parameters for the resized window's width (_w) and height (_h)
void CMyApp::Resize(int _w, int _h)
{
	windowDims = glm::ivec2(_w, _h);
	glViewport(0, 0, _w, _h);
}

// For handling other, more exotic events that haven't been handled yet
// https://wiki.libsdl.org/SDL3/SDL_Event
void CMyApp::OtherEvent(const SDL_Event& ev)
{

}