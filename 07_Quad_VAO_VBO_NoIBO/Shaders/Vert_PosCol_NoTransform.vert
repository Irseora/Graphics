#version 430

// variables from VBO
layout( location = 0 ) in vec3 inputObjectSpacePosition;
layout( location = 1 ) in vec3 inputColor;

uniform mat4 VP;

// the values to be passed on in the pipeline
out vec3 color;

void main()
{
  // gl_Position MUST always be a vec4.
  // Since the input position is a vec3, we append a 1.0 to it.
	gl_Position  = VP * vec4( inputObjectSpacePosition, 1.0 );
	color = inputColor;
}