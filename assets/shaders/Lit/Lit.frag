#version 430
in vec3 vPosition;
in vec4 vColor;
in vec2 vUV;
in vec3 vNormal;

layout (location = 0) out vec4 outColor;
layout (location = 1) out vec4 outNormal;
layout (location = 2) out vec4 outUV;

uniform sampler2D uAlbedoTex;

uniform vec3 uViewPos;


const uint MAX_LIGHTS = 10;
const float SHADOW_BIAS = 0.7;

struct Light {
  vec3 position;
  vec4 color;
  float radius;
};

uniform samplerCube uShadowMaps[MAX_LIGHTS];
uniform Light uLights[MAX_LIGHTS];
uniform vec3 uAmbientLighting;


const int MAX_SAMPLES = 20;
const vec3 sampleOffsetDirections[MAX_SAMPLES] = vec3[](
  vec3( 1,  1,  1), vec3( 1, -1,  1), vec3(-1, -1,  1), vec3(-1,  1,  1), 
  vec3( 1,  1, -1), vec3( 1, -1, -1), vec3(-1, -1, -1), vec3(-1,  1, -1),
  vec3( 1,  1,  0), vec3( 1, -1,  0), vec3(-1, -1,  0), vec3(-1,  1,  0),
  vec3( 1,  0,  1), vec3(-1,  0,  1), vec3( 1,  0, -1), vec3(-1,  0, -1),
  vec3( 0,  1,  1), vec3( 0, -1,  1), vec3( 0, -1, -1), vec3( 0,  1, -1)
);

float CalculateShadow(vec3 position, float radius, samplerCube shadowMap) {
  vec3 lightToFrag = vPosition - position;
  float currentDepth = length(lightToFrag);

  vec3 lightDir = normalize(position - vPosition);
  float bias = max(SHADOW_BIAS * (1.0 - dot(normalize(vNormal), lightDir)), SHADOW_BIAS * 0.1);

  if(currentDepth - bias > radius) return 0;

  float shadow = 0;
  float diskRadius = (currentDepth / radius) * .04;

  int samples = clamp(8 + int((MAX_SAMPLES - 8) * (1 - distance(uViewPos, vPosition) / radius * 5.0)), 8, MAX_SAMPLES);
  for(int i = 0; i < samples; i++) {
    float closestDepth = texture(shadowMap, lightToFrag + sampleOffsetDirections[i] * diskRadius).r;
    closestDepth *= radius; // Undo [0, 1] normalization
    if(currentDepth - bias > closestDepth) shadow += 1.0;
  }
  shadow /= float(samples);
  
  // float closestDepth = texture(shadowMap, lightToFrag).r;
  // closestDepth *= radius; // Undo [0, 1] normalization
  // if(currentDepth - bias > closestDepth) shadow = 1.0;

  return shadow;
}
vec3 SampleLight(int _lightIndex) {
  const Light light = uLights[_lightIndex];

  vec3 direction = light.position - vPosition;
  float dist = length(direction);
  if(dist > light.radius) return vec3(0);
  float d = clamp(dot(vNormal, normalize(direction)), 0,1);

  if(d <= 0) return vec3(0);
  float attenuation = (1 - (dist / light.radius)) * d;
  float shadow = CalculateShadow(light.position, light.radius, uShadowMaps[_lightIndex]);

  vec4 lightColor = light.color;

  return lightColor.rgb * lightColor.a * attenuation * (1 - shadow);
}
vec3 CalculateLighting() {
  vec3 pointLightSum = vec3(0);
  for(int i = 0; i < MAX_LIGHTS; i++) pointLightSum += SampleLight(i);
  return (texture(uAlbedoTex, vUV) * vColor).rgb * (pointLightSum + uAmbientLighting);
}
void main() {
  outColor  = vec4(vColor.rgb * CalculateLighting(), 1);
  outNormal = vec4(normalize(vNormal), 1);
  outUV     = vec4(vUV, 0, 1);
}
