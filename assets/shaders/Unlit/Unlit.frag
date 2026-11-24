#version 430
in vec4 vColor;
in vec2 vUV;
in vec3 vNormal;

layout (location = 0) out vec4 outColor;
layout (location = 1) out vec4 outNormal;

uniform sampler2D uAlbedoTex;


//try and get normal maps working
//try and get normal maps working
//try and get normal maps working
//try and get normal maps working
//try and get normal maps working


uniform bool uNormalView;
uniform bool uUVView;
void main() {
  outNormal = vec4(normalize(vNormal), 1);

       if(uNormalView) outColor = outNormal;
  else if(uUVView)     outColor = vec4(vUV, 0, 1);
  
  else outColor = texture(uAlbedoTex, vUV) * vColor;
}
