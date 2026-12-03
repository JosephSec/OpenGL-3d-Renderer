#version 430 core
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aUV;
layout (location = 3) in vec3 aNormal;

layout (location = 4) in mat4 aModel;


out vec3 vPosition;
out vec4 vColor;
out vec2 vUV;
out vec3 vNormal;

uniform mat4 uProj;
uniform mat4 uView;
uniform mat4 uModel;
uniform bool uInstanced;

uniform float uScale;
uniform float uT;


void main() {
  vec4 topColor    = vec4(.3, .5, .2, 1);
  vec4 bottomColor = vec4(.5, .4, .3, 1);

  vColor = topColor + (bottomColor - topColor) * (uScale - aPosition.y);
  vUV    = aUV;

  mat4 model = uInstanced ? aModel : uModel;
  vec4 worldPos = model * vec4(aPosition, 1);

  vPosition = worldPos.xyz;
  vNormal = normalize(transpose(inverse(mat3(model))) * aNormal);

  vec3 instancePos = model[3].xyz;

  // Roots stay fixed, tips swing freely
  float flex = aPosition.y * aPosition.y;

  // Per-blade spatial phase — breaks up grid uniformity
  float phase = instancePos.x * 1.7 + instancePos.z * 2.3;

  // Primary sway — slow, large, directional (x and z separately)
  float swayX = sin(uT * 1.1 + phase) * 0.6;
  float swayZ = sin(uT * 0.9 + phase * 0.8 + 1.57) * 0.4;

  // Secondary turbulence — faster, smaller rustling layer
  float turbX = sin(uT * 3.5 + phase * 1.3) * 0.12;
  float turbZ = cos(uT * 2.8 + phase * 1.6) * 0.10;

  // Gust — slow amplitude modulation so wind surges and eases
  float gust = 0.5 + 0.5 * sin(uT * 0.25 + phase * 0.4);

  float displaceX = (swayX + turbX) * gust * flex;
  float displaceZ = (swayZ + turbZ) * gust * flex;

  vec3 vertPos = aPosition + vec3(displaceX, 0.0, displaceZ);
  gl_Position  = uProj * uView * worldPos;
}
