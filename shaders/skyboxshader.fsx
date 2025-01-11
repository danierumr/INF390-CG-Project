#version 330

struct LightProperties {
   bool isEnabled;
   bool isLocal;
   bool isSpot;
   vec3 ambient;
   vec3 color;
   vec3 position;
   vec3 coneDirection;
   float spotCosCutoff;
   float spotExponent;
   float constantAttenuation;
   float linearAttenuation;
   float quadraticAttenuation;
};

out vec4 FragColor;
in vec4 vs_Color;
in vec3 vs_Normal;
in vec4 vs_Position;
in vec3 vs_TexCoord;
uniform samplerCube gSampler;
uniform int Texture_combiner;


// the set of lights to apply, per invocation of this shader
const int MaxLights = 8;
uniform LightProperties Lights[MaxLights];

uniform float Shininess;
uniform float Strength;

void main()
{
    

   

   FragColor = texture(gSampler, vs_TexCoord);
   



}
