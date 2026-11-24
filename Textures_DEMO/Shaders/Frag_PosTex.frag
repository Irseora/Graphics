#version 430

// per-fragment attributes coming in from the pipeline
in vec2 textureCoords;

// output value - the color of the fragment
out vec4 outputColor;

// texture sampling object
uniform sampler2D textureImage;

void main()
{
	outputColor = texture( textureImage, textureCoords );
}