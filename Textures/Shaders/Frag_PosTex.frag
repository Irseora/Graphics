#version 430

// per-fragment attributes coming in from the pipeline
in vec2 textureCoords;

// output value - the color of the fragment
out vec4 outputColor;

// texture sampling object
uniform sampler2D textureImage;

uniform int state;

void main()
{
	if (state == 0) 	// pyramid
	{
		outputColor = texture( textureImage, textureCoords );
	} else {			// fence
		vec4 col = texture( textureImage, textureCoords );

		if (col.r < 0.001)
		{
			discard;
		}

		outputColor = col;
	}
}