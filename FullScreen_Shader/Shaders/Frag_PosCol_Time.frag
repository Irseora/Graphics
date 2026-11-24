#version 430

// per-fragment attributes coming in from the pipeline
in vec4 color;

// output value - the color of the fragment
out vec4 outputColor;

// !!!!! MAGIC !!!!
// We will learn more about this later...
uniform float ElapsedTimeInSec = 0.0;
// !!!!!!!!!!!!

void main()
{
	outputColor = color;
}