#version 430

// per-fragment attributes coming in from the pipeline
in vec3 worldPosition;
in vec3 worldNormal;
in vec2 textureCoords;

// output value - the color of the fragment
out vec4 outputColor;

// For cash non-lighting
uniform bool isCash = false;

// texture sampling object
uniform sampler2D textureImage;

// uniform vec3 cameraPosition;

// light source properties
// uniform vec4 lightPosition = vec4( 0.0, 1.0, 0.0, 0.0);

// uniform vec3 La = vec3(0.0, 0.0, 0.0 );
// uniform vec3 Ld = vec3(1.0, 1.0, 1.0 );
// uniform vec3 Ls = vec3(1.0, 1.0, 1.0 );

// uniform float lightConstantAttenuation    = 1.0;
// uniform float lightLinearAttenuation      = 0.0;
// uniform float lightQuadraticAttenuation   = 0.0;

// material properties

// uniform vec3 Ka = vec3( 1.0 );
// uniform vec3 Kd = vec3( 1.0 );
// uniform vec3 Ks = vec3( 1.0 );

// uniform float Shininess = 50.0;

// For alternating police light (comes in from pipeline)
uniform vec3 policeLightPosition;
uniform vec3 policeLightLa;	// Ambient
uniform vec3 policeLightLd;	// Diffuse
uniform vec3 policeLightLs;	// Specular

// For pick-up light
uniform vec3 pickupLightPosition;
uniform bool pickupLightActive = false;

uniform vec3 eyepos;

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

vec3 lighting(LightProperties light, vec3 position, vec3 normal, MaterialProperties material)
{
	vec3 ambient = light.La * material.Ka;
	
	// pos of light

	vec3 toLight = vec3(0.0);
	float attenuation = 1.0;

	if (light.pos.w == 0){
		vec3 toLightVector = light.pos.xyz - position;
		float dist = length(toLightVector);
		toLight = normalize(toLightVector);

		attenuation = 1.0 / (
			light.constantAttenuation +
			light.linearAttenuation * dist +
			light.quadraticAttenuation * dist * dist
		);
	}else{
		toLight = normalize(light.pos.xyz);
	}

	//											color of light
	vec3 diffuse = max(dot(toLight,normal),0.0) * light.Ld * material.Kd;
	
	vec3 toEye = normalize(eyepos - position);
	vec3 toReflection = normalize(reflect(-toLight,normal));
	vec3 specular = pow(max(dot(toEye, toReflection), 0.0), material.Shininess) 
					* light.Ls * material.Ks;
	
	return (ambient + diffuse + specular) * attenuation;
}

void main()
{
	vec4 textureColor = texture(textureImage, textureCoords);
	vec3 shadedColor = vec3(0);

	if (isCash)
	{
		outputColor = textureColor;
		return;
	}

	// General material for everything but cash
	MaterialProperties material;
	material.Ka = vec3(1.0, 1.0, 1.0);	// Ambient
	material.Kd = vec3(1.0, 1.0, 1.0);	// Diffuse
	material.Ks = vec3(1.0, 1.0, 1.0);	// Specular
	material.Shininess = 50;

	// Moonlight
	LightProperties moonLight;
	moonLight.pos = vec4(0.0, 5.0, 0.0, 0.0);
	moonLight.La  = vec3(0.2, 0.2, 0.2);
	moonLight.Ld  = vec3(0.6, 0.6, 0.6);
	moonLight.Ls  = vec3(1.0, 1.0, 1.0);
	moonLight.constantAttenuation = 0.0;
	moonLight.linearAttenuation = 0.0;
	moonLight.quadraticAttenuation = 0.05;
	shadedColor += lighting(moonLight, worldPosition, normalize(worldNormal), material);

	// Police light
	LightProperties policeLight;
	policeLight.pos = vec4(policeLightPosition, 0.0);
	policeLight.La  = policeLightLa;
	policeLight.Ld  = policeLightLd;
	policeLight.Ls  = policeLightLs;
	policeLight.constantAttenuation = 0.001;
	policeLight.linearAttenuation = 0.25;
	policeLight.quadraticAttenuation = 0.0;
	shadedColor += lighting(policeLight, worldPosition, normalize(worldNormal), material);

	// Pick-up light
	if (pickupLightActive)
	{
		LightProperties pickupLight;
		pickupLight.pos = vec4(pickupLightPosition, 0.0);
		pickupLight.La  = vec3(0.0, 0.0, 0.0);
		pickupLight.Ld  = vec3(0.0, 1.0, 0.0);
		pickupLight.Ls  = vec3(0.0, 1.0, 0.0);
		pickupLight.constantAttenuation = 0.001;
		pickupLight.linearAttenuation = 0.0;
		pickupLight.quadraticAttenuation = 0.5;
		shadedColor += lighting(pickupLight, worldPosition, normalize(worldNormal), material);
	}


	// vec3 colors[4] = vec3[4](
	// 	vec3(1,1,0),
	// 	vec3(1,0,0),
	// 	vec3(0,1,0),
	// 	vec3(0,0,1)
	// );

	// vec3 positions[4] = vec3[4](
	// 	vec3(-5,2,-5),
	// 	vec3(5,2,5),
	// 	vec3(5,2,-5),
	// 	vec3(-5,2,5)
	// );

	// Sum all shadedColor;
	// Then multiply with texture;

	// for (int i=0; i<4; i++){
	// 	// 0 means it a point light
	// 	light.pos.w = 0;
	// 	light.pos.xyz = positions[i];
	// 	light.Ld = colors[i];
	// 	shadedColor +=	lighting(light, worldPosition, normalize(worldNormal), material);
	// }

	// 1 means its a directional light
	// light.pos.w = 1;
	// light.pos.xyz = vec3(1,1,1);
	// light.Ld = vec3(1);
	// shadedColor += lighting(light, worldPosition, normalize(worldNormal), material);

	//outputColor = vec4(shadedColor, 1) * texture(textureImage, textureCoords);
	outputColor = vec4(shadedColor * textureColor.rgb, textureColor.a);
}