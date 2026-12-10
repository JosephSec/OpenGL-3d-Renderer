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


uniform mat4 uLightSpace;

out VS_OUT {
  vec4 fragPosLightSpace;
} vs_out;


void main() {
  vColor = aColor;
  vUV = aUV;

  mat4 model = uInstanced? aModel : uModel;
  vNormal = normalize(transpose(inverse(mat3(model))) * aNormal);

  const vec4 fragPos = model * vec4(aPosition, 1);

  vs_out.fragPosLightSpace = uLightSpace * fragPos;

  vPosition = fragPos.xyz;
  gl_Position = uProj * uView * fragPos;
}
