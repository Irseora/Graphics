#version 430

// local variables: two arrays
vec4 positions[12] = vec4[12](
	vec4(-0.5, -0.5, 0, 1),
	vec4( 0.5, -0.5, 0, 1),
	vec4(-0.5,  0.5, 0, 1),

	vec4(-0.5,  0.5, 0, 1),
	vec4( 0.5, -0.5, 0, 1),
	vec4( 0.5,  0.5, 0, 1),

	vec4(-0.5,  0.5, 0, 1),
	vec4( 0.5,  0.5, 0, 1),
	vec4( 0.0,  1, 0, 1),

	vec4(-0.5,  0.5, 0, 1),
	vec4(-0.5, -0.5, 0, 1),
	vec4( -1.0,  0, 0, 1)
);

vec4 colors[12] = vec4[12](
	vec4(1, 0, 0, 1),
	vec4(0, 1, 0, 1),
	vec4(0, 0, 1, 1),

	vec4(0, 0, 1, 1),
	vec4(0, 1, 0, 1),
	vec4(1, 1, 1, 1),

	vec4(0, 0, 1, 1),
	vec4(0, 1, 0, 1),
	vec4(1, 1, 1, 1),

	vec4(0, 0, 1, 1),
	vec4(0, 1, 0, 1),
	vec4(1, 1, 1, 1)
);


// values to forward in the pipeline
out vec4 color;

// uniform float trx;
uniform mat4 matrix;

void main()	
{
	// gl_VertexID: https://www.khronos.org/registry/OpenGL-Refpages/gl4/html/gl_VertexID.xhtml
	gl_Position  = positions[gl_VertexID] * matrix;
	color = colors[gl_VertexID];
}