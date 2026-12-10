#version 430
in vec3 vPosition;
in vec4 vColor;
in vec2 vUV;
in vec3 vNormal;

layout (location = 0) out vec4 outColor;
layout (location = 1) out vec4 outNormal;
layout (location = 2) out vec4 outUV;

uniform sampler2D uAlbedoTex;
uniform sampler2D uShadowTex;


in VS_OUT {
  vec4 fragPosLightSpace;
} fs_in;


struct Light {
  vec3 position;
  vec4 color;
  float radius;
};

const uint MAX_LIGHTS = 10;
uniform Light uLights[MAX_LIGHTS];
uniform vec3 uAmbientLighting;

float CalculateShadow() {
  vec3 projCoords = fs_in.fragPosLightSpace.xyz / fs_in.fragPosLightSpace.w;
  projCoords = projCoords * .5 + .5;

  float closestDepth = texture(uShadowTex, projCoords.xy).r;
  float currentDepth = projCoords.z;

  if(
    projCoords.x < 0 || projCoords.x > 1 ||
    projCoords.y < 0 || projCoords.y > 1 ||
    projCoords.z < 0 || projCoords.z > 1
  ) return 0;

  float bias = .005;
  float shadow = 0.0;
  vec2 texelSize = 1.0 / textureSize(uShadowTex, 0);
  for(int x = -1; x <= 1; ++x) {
    for(int y = -1; y <= 1; ++y) {
      float pcfDepth = texture(uShadowTex, projCoords.xy + vec2(x, y) * texelSize).r; 
      shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        
    }    
  }
  shadow /= 9.0;

  return shadow;
}
void main() {
  const vec4 color = texture(uAlbedoTex, vUV) * vColor;

  vec3 totalLight = uAmbientLighting;
  for(int i = 0; i < MAX_LIGHTS; i++) {
    vec3 direction = uLights[i].position - vPosition;
    float dist = length(direction);
    if(dist > uLights[i].radius) continue;
    float d = clamp(dot(vNormal, normalize(direction)), 0,1);

    totalLight += uLights[i].color.rgb * (1 - (dist / uLights[i].radius)) * d;
  }

  outColor = color * vec4(totalLight * (1 - CalculateShadow()), 1);
  // outColor = vec4(vec3(texture(uShadowTex, vUV).r), 1) * vColor;
  // outColor = vec4(vec3(CalculateShadow()), 1) * vColor;
  outNormal = vec4(normalize(vNormal), 1);
  outUV     = vec4(normalize(vUV), 0, 1);
}
