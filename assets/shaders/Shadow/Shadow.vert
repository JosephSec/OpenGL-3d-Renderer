#version 430 core
layout (location = 0) in vec3 aPosition;

layout (location = 4) in mat4 aModel;

out vec3 vWorldPos;

uniform mat4 uLightSpace;
uniform mat4 uModel;
uniform bool uInstanced;


void main() {
  const mat4 model = uInstanced? aModel : uModel;

  vec4 worldPos = model * vec4(aPosition, 1);
  vWorldPos = worldPos.xyz;
  gl_Position = uLightSpace * worldPos;
}
