#version 430 core
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aUV;
layout (location = 3) in vec3 aNormal;

layout (location = 4) in mat4 aModel;


out vec4 vColor;
out vec2 vUV;
out vec3 vNormal;

uniform mat4 uProj;
uniform mat4 uView;
uniform mat4 uModel;
uniform bool uInstanced;

uniform float uT;


void main() {
  vec4 topColor = vec4(.3,.5,.2,1);
  vec4 bottomColor = vec4(.5,.4,.3,1);

  vColor = topColor + (bottomColor - topColor) * (1 - aPosition.y);
  vUV = aUV;

  mat4 model = uInstanced? aModel : uModel;
  vNormal = normalize(transpose(inverse(mat3(model))) * aNormal);


  vec3 instancePos = model[3].xyz;

  float sway = sin(uT) * pow(aPosition.y * .5, 2);
  float timing = sin(uT) * cos(uT);

  vec3 vertPos = vec3(aPosition.xy, sway * timing);
  gl_Position = uProj * uView * model * vec4(vertPos, 1);
}
