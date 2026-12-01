#version 430
in vec3 vPosition;
in vec4 vColor;
in vec2 vUV;
in vec3 vNormal;

layout (location = 0) out vec4 outColor;
layout (location = 1) out vec4 outNormal;
layout (location = 2) out vec4 outUV;

uniform sampler2D uAlbedoTex;


//try and get normal maps working
//try and get normal maps working
//try and get normal maps working
//try and get normal maps working
//try and get normal maps working


struct Light {
  vec3 position;
  vec4 color;
  float radius;
};

const uint MAX_LIGHTS = 10;
uniform Light uLights[MAX_LIGHTS];
uniform vec3 uAmbientLighting;

void main() {
  vec3 totalLight = uAmbientLighting;
  for(int i = 0; i < MAX_LIGHTS; i++) {
    vec3 direction = uLights[i].position - vPosition;
    float dist = length(direction);
    if(dist > uLights[i].radius) continue;
    float d = clamp(dot(vNormal, normalize(direction)), 0,1);

    totalLight += uLights[i].color.rgb * (1 - (dist / uLights[i].radius)) * d;
  }

  outColor = texture(uAlbedoTex, vUV) * vColor * vec4(totalLight, 1);

  outNormal = vec4(normalize(vNormal), 1);
  outUV     = vec4(normalize(vUV), 0, 1);
}
