#version 430
in vec3 vPosition;
in vec4 vColor;
in vec2 vUV;
in vec3 vNormal;

layout (location = 0) out vec4 outColor;
layout (location = 1) out vec4 outNormal;
layout (location = 2) out vec4 outUV;

uniform sampler2D uAlbedoTex;


const uint MAX_LIGHTS = 10;

struct Light {
  vec3 position;
  vec4 color;
  float radius;
  samplerCube shadowMap;
};

uniform Light uLights[MAX_LIGHTS];
uniform vec3 uAmbientLighting;


float CalculateShadow(Light light) {
  vec3 fragToLight = vPosition - light.position;
  float currentDepth = length(fragToLight);

  float shadow = 0;

  vec3 lightDir = normalize(light.position - vPosition);
  float bias = max(0.05 * (1.0 - dot(normalize(vNormal), lightDir)), 0.005);
  float diskRadius = currentDepth * 0.005;

  float closestDepth = texture(light.shadowMap, fragToLight).r * light.radius;
  if(currentDepth - bias > closestDepth) shadow += 1;

  return shadow;
}
vec3 SampleLight(int _lightIndex) {
  vec3 direction = uLights[_lightIndex].position - vPosition;
  float dist = length(direction);
  if(dist > uLights[_lightIndex].radius) return vec3(0);
  float d = clamp(dot(vNormal, normalize(direction)), 0,1);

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
  const vec4 color = texture(uAlbedoTex, vUV) * vColor;

  outColor  = vec4(CalculateLighting(), 1);
  
  // outColor  = vec4(vec3(CalculateShadow(uLights[0])), 1);

  outNormal = vec4(normalize(vNormal), 1);
  outUV     = vec4(normalize(vUV), 0, 1);
}
