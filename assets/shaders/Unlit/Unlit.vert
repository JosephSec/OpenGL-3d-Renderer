#version 430 core
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aUV;
layout (location = 3) in vec2 aNormal;

layout (location = 4) in mat4 aModel;


out vec4 vColor;
out vec2 vUV;

uniform mat4 uProj;
uniform mat4 uView;
uniform mat4 uModel;
uniform bool uInstanced;


void main() {
  vColor = aColor;
  vUV = aUV;

  mat4 model = uInstanced? aModel : uModel;

  gl_Position = uProj * uView * model * vec4(aPosition, 1);
}