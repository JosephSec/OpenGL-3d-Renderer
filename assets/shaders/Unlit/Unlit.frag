#version 430
in vec4 vColor;
in vec2 vUV;
in vec3 vNormal;

layout (location = 0) out vec4 outColor;
layout (location = 1) out vec4 outNormal;
layout (location = 2) out vec4 outUV;

uniform sampler2D uAlbedoTex;


void main() {
  outColor = vec4(vColor.rgb * texture(uAlbedoTex, vUV).rgb, 1);
  outNormal = vec4(normalize(vNormal), 1);
  outUV     = vec4(normalize(vUV), 0, 1);
}
