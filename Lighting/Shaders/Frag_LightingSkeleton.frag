#version 430

// per-fragment attributes coming in from the pipeline
in vec3 worldPosition;
in vec3 worldNormal;
in vec2 textureCoords;

// output value - the color of the fragment
out vec4 outputColor;

// texture sampling object
uniform sampler2D textureImage;

// uniform vec3 cameraPosition;

// light source properties
uniform vec4 lightPosition = vec4( 0.0, 1.0, 0.0, 0.0);

uniform vec3 La = vec3(0.0, 0.0, 0.0 );
uniform vec3 Ld = vec3(1.0, 1.0, 1.0 );
uniform vec3 Ls = vec3(1.0, 1.0, 1.0 );

uniform float lightConstantAttenuation    = 1.0;
uniform float lightLinearAttenuation      = 0.0;
uniform float lightQuadraticAttenuation   = 0.0;

// material properties

uniform vec3 Ka = vec3( 1.0 );
uniform vec3 Kd = vec3( 1.0 );
uniform vec3 Ks = vec3( 1.0 );

uniform float Shininess = 20.0;

/* some help:
	- normalize:  http://www.opengl.org/sdk/docs/manglsl/xhtml/normalize.xml
	- dot product:   http://www.opengl.org/sdk/docs/manglsl/xhtml/dot.xml
	- clamp: http://www.opengl.org/sdk/docs/manglsl/xhtml/clamp.xml
	- reflect: http://www.opengl.org/sdk/docs/manglsl/xhtml/reflect.xml
			 reflect(incoming_ray_direction, normal);
	- pow: http://www.opengl.org/sdk/docs/manglsl/xhtml/pow.xml
			 pow(base, exponent);
*/

struct LightProperties
{
	vec4 pos;
	vec3 La;
	vec3 Ld;
	vec3 Ls;
	float constantAttenuation;
	float linearAttenuation;
	float quadraticAttenuation;
};

struct MaterialProperties
{
	vec3 Ka;
	vec3 Kd;
	vec3 Ks;
	float Shininess;
};

vec3 lighting(LightProperties light, vec3 position, vec3 normal, MaterialProperties material, vec3 colors[4], vec3 positions[4])
{
	// Could add attenuation = strength of the light,
	// but not needed on exam

	vec3 toLight = 0.0;
	if (light.pos.w = 0.0){
		toLight = normalize(light.pos.xyz - position);
	} else {
		toLight = normalize(light.pos.xyz);
	}

	vec3 toReflection = normalize(reflect(-toLight, normal));
	vec3 toEye = normalize(eyepos - position);

	vec3 ambient = vec3(0);
	vec3 diffuse = max(dot(toLight, normal), 0) * light.Ld;
	vec3 specular = pow(max(dot(toEye, toReflection), 0.0), 50.0) * vec3(1);

	return ambient + diffuse + specular;
}

void main()
{
	LightProperties light;
	light.pos = lightPosition;
	light.La = La;
	light.Ld = Ld;
	light.Ls = Ls;
	light.constantAttenuation = lightConstantAttenuation;
	light.linearAttenuation = lightLinearAttenuation;
	light.quadraticAttenuation = lightQuadraticAttenuation;

	MaterialProperties material;
	material.Ka = Ka;
	material.Kd = Kd;
	material.Ks = Ks;
	material.Shininess = Shininess;

	uniform vec3 eyepos;

	// Sum all shaded color, then multiply with texture
	vec3 colors[4] = vec3[4](
		vec3(1,1,0),
		vec3(1,0,0),
		vec3(0,1,0),
		vec3(0,0,1)
	);
	vec3 positions[4] = vec3[4](
		vec3(-5,2,-5),
		vec3(5,2,5),
		vec3(5,2,-5),
		vec3(-5,2,5)
	);

	vec3 shadedColor = vec3(0);
	for (int i = 0; i < 4; i++)
	{
		light.pos.xyz = positions[i];
		light.pos.w = 0.0;
		light.Ld = colors[i];
		shadedColor += lighting(light, worldPosition, normalize(worldNormal), material, colors, positions);
	}
	//vec3 shadedColor = lighting(light, worldPosition, normalize(worldNormal), material, colors, positions);

	// 0 = point light
	// 1 = directional light (sun)
	light.pos.w = 1.0;
	light.pos.xyz = vec3(1,1,1);
	light.Ld = vec3(1);
	shadedColor += lighting(light, worldPosition, normalize(worldNormal), material, colors, positions);

	outputColor = vec4(shadedColor, 1) * texture(textureImage, textureCoords);
}