#pragma once
#include "GLUtils.hpp" // MeshObject  and  Vertex

//
// Geometry creation functions
//

// Cube
inline MeshObject<Vertex> createCube()
{
	MeshObject<Vertex> mesh;

	mesh.vertexArray = {
		// Front face
		{{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}}, // Bottom-left
		{{0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},  // Bottom-right
		{{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},   // Top-right
		{{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},  // Top-left

		// Back face
		{{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}}, // Bottom-left
		{{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},// Bottom-right
		{{-0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}}, // Top-right
		{{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},  // Top-left

		// Left face
		{{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},// Bottom-left
		{{-0.5f, -0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}}, // Bottom-right
		{{-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},  // Top-right
		{{-0.5f, 0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}}, // Top-left

		// Right face
		{{0.5f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},  // Bottom-left
		{{0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}}, // Bottom-right
		{{0.5f, 0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},  // Top-right
		{{0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},   // Top-left

		// Top face
		{{-0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},  // Bottom-left
		{{0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},   // Bottom-right
		{{0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},  // Top-right
		{{-0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}}, // Top-left

		// Bottom face
		{{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},// Bottom-left
		{{0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}}, // Bottom-right
		{{0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},  // Top-right
		{{-0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}}, // Top-left
	};

	mesh.indexArray = {// Front face
		0, 1, 2, 2, 3, 0,
		// Back face
		4, 5, 6, 6, 7, 4,
		// Left face
		8, 9, 10, 10, 11, 8,
		// Right face
		12, 13, 14, 14, 15, 12,
		// Top face
		16, 17, 18, 18, 19, 16,
		// Bottom face
		20, 21, 22, 22, 23, 20 };

	return mesh;
}

// Quad 
inline MeshObject<Vertex> createQuad()
{
	MeshObject<Vertex> quadMeshCPU;

	quadMeshCPU.vertexArray =
	{
		{ glm::vec3( -0.5, 0 ,  0.5),glm::vec3( 0.0, 1.0, 0.0 ), glm::vec2( 0.0, 0.0 ) },
		{ glm::vec3(  0.5, 0 ,  0.5),glm::vec3( 0.0, 1.0, 0.0 ), glm::vec2( 1.0, 0.0 ) },
		{ glm::vec3( -0.5, 0 , -0.5),glm::vec3( 0.0, 1.0, 0.0 ), glm::vec2( 0.0, 1.0 ) },
		{ glm::vec3(  0.5, 0 , -0.5),glm::vec3( 0.0, 1.0, 0.0 ), glm::vec2( 1.0, 1.0 ) },
		{ glm::vec3( -0.5, 0 ,  0.5),glm::vec3( 0.0,-1.0, 0.0 ), glm::vec2( 0.0, 0.0 ) },
		{ glm::vec3(  0.5, 0 ,  0.5),glm::vec3( 0.0,-1.0, 0.0 ), glm::vec2( 1.0, 0.0 ) },
		{ glm::vec3( -0.5, 0 , -0.5),glm::vec3( 0.0,-1.0, 0.0 ), glm::vec2( 0.0, 1.0 ) },
		{ glm::vec3(  0.5, 0 , -0.5),glm::vec3( 0.0,-1.0, 0.0 ), glm::vec2( 1.0, 1.0 ) }
	};

	quadMeshCPU.indexArray =
	{
		0, 1, 2,
		1, 3, 2,
		6, 7, 5,
		6, 5, 4
	};

	return quadMeshCPU;
}

// Pyramid
inline MeshObject<Vertex> createPyramid()
{
	MeshObject<Vertex> pyramidMeshCPU;

	static constexpr float SQRT_2 = glm::root_two<float>();

	glm::vec3 normals[5] = {
	  glm::vec3(0,-1,0),
	  glm::normalize(glm::vec3(0,       1,  -SQRT_2)),
	  glm::normalize(glm::vec3(-SQRT_2, 1,        0)),
	  glm::normalize(glm::vec3(0,       1,   SQRT_2)),
	  glm::normalize(glm::vec3(SQRT_2,  1,        0))
	};

	pyramidMeshCPU.vertexArray =
	{
		// Base
		{ glm::vec3(-1.0f,    0.0f, -1.0f), normals[0], glm::vec2(0.0f, 0.0f) },
		{ glm::vec3( 1.0f,    0.0f, -1.0f), normals[0], glm::vec2(1.0f, 0.0f) },
		{ glm::vec3(-1.0f,    0.0f,  1.0f), normals[0], glm::vec2(0.0f, 1.0f) },
		{ glm::vec3( 1.0f,    0.0f,  1.0f), normals[0], glm::vec2(1.0f, 1.0f) },

		// Peak
		{ glm::vec3(0.0f,  SQRT_2,  0.0f), normals[1], glm::vec2(0.5, 1.0f) },
		{ glm::vec3(0.0f,  SQRT_2,  0.0f), normals[2], glm::vec2(0.5, 1.0f) },
		{ glm::vec3(0.0f,  SQRT_2,  0.0f), normals[3], glm::vec2(0.5, 1.0f) },
		{ glm::vec3(0.0f,  SQRT_2,  0.0f), normals[4], glm::vec2(0.5, 1.0f) },

		// Faces
		{ glm::vec3( 1.0f,    0.0f, -1.0f), normals[1], glm::vec2(0.0f, 0.0f) },
		{ glm::vec3(-1.0f,    0.0f, -1.0f), normals[1], glm::vec2(1.0f, 0.0f) },

		{ glm::vec3(-1.0f,    0.0f, -1.0f), normals[2], glm::vec2(0.0f, 0.0f) },
		{ glm::vec3(-1.0f,    0.0f,  1.0f), normals[2], glm::vec2(1.0f, 0.0f) },

		{ glm::vec3(-1.0f,    0.0f,  1.0f), normals[3], glm::vec2(0.0f, 0.0f) },
		{ glm::vec3( 1.0f,    0.0f,  1.0f), normals[3], glm::vec2(1.0f, 0.0f) },

		{ glm::vec3( 1.0f,    0.0f,  1.0f), normals[4], glm::vec2(0.0f, 0.0f) },
		{ glm::vec3( 1.0f,    0.0f, -1.0f), normals[4], glm::vec2(1.0f, 0.0f) }
	};

	pyramidMeshCPU.indexArray =
	{
		0,1,2,
		2,1,3,
		4,8,9,
		5,10,11,
		6,12,13,
		7,14,15
	};

	return pyramidMeshCPU;
}