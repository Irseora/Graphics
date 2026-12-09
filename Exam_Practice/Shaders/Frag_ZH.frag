#version 430

// per-fragment attributes coming in from the pipeline
in vec3 worldPosition;
in vec3 worldNormal;
in vec2 textureCoords;

// output value - the color of the fragment
out vec4 outputColor;

// texture sampling object
uniform sampler2D textureImage;

void main()
{
	outputColor = texture( textureImage, textureCoords );

	// normal vector debug:
	//outputColor = vec4( worldNormal * 0.5 + 0.5, 1.0 );
}