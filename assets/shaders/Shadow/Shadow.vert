#version 430 core
layout (location = 0) in vec3 aPosition;

out vec3 vWorldPos;

uniform mat4 uLightSpace;
uniform mat4 uModel;


void main() {
  vec4 worldPos = uModel * vec4(aPosition, 1);
  vWorldPos = worldPos.xyz;
  gl_Position = uLightSpace * worldPos;
}
