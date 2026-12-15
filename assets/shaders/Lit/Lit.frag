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
  samplerCube shadowMap;
};

uniform Light uLights[MAX_LIGHTS];
uniform vec3 uAmbientLighting;


const vec3 sampleOffsetDirections[20] = vec3[](
  vec3( 1,  1,  1), vec3( 1, -1,  1), vec3(-1, -1,  1), vec3(-1,  1,  1), 
  vec3( 1,  1, -1), vec3( 1, -1, -1), vec3(-1, -1, -1), vec3(-1,  1, -1),
  vec3( 1,  1,  0), vec3( 1, -1,  0), vec3(-1, -1,  0), vec3(-1,  1,  0),
  vec3( 1,  0,  1), vec3(-1,  0,  1), vec3( 1,  0, -1), vec3(-1,  0, -1),
  vec3( 0,  1,  1), vec3( 0, -1,  1), vec3( 0, -1, -1), vec3( 0,  1, -1)
);
float CalculateShadow(Light light) {
  vec3 fragToLight = vPosition - light.position;
  float currentDepth = length(fragToLight);

  vec3 lightDir = normalize(light.position - vPosition);
  float bias = max(SHADOW_BIAS * (1.0 - dot(normalize(vNormal), lightDir)), SHADOW_BIAS * 0.1);

  if(currentDepth - bias > light.radius) return 0;

  float shadow = 0.0;
  int samples = 20;

  float diskRadius = (currentDepth / light.radius) * .04;

  for(int i = 0; i < samples; ++i) {
    float closestDepth = texture(light.shadowMap, fragToLight + sampleOffsetDirections[i] * diskRadius).r;
    closestDepth *= light.radius; // Undo [0, 1] normalization
    if(currentDepth - bias > closestDepth) {
      shadow += 1.0;
    }
  }
  shadow /= float(samples);

  return shadow;
}
vec3 SampleLight(int _lightIndex) {
  vec3 direction = uLights[_lightIndex].position - vPosition;
  float dist = length(direction);
  if(dist > uLights[_lightIndex].radius) return vec3(0);
  float d = clamp(dot(vNormal, normalize(direction)), 0,1);

  if(d <= 0) return vec3(0);
  float attenuation = (1 - (dist / uLights[_lightIndex].radius)) * d;
  float shadow = CalculateShadow(uLights[_lightIndex]);

  vec4 lightColor = uLights[_lightIndex].color;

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
