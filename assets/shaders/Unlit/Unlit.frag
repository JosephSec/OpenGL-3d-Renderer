#version 430
in vec4 vColor;
in vec2 vUV;
in vec3 vNormal;

out vec4 fragColor;

uniform sampler2D uAlbedoTex;


//try and get normal maps working
//try and get normal maps working
//try and get normal maps working
//try and get normal maps working
//try and get normal maps working


uniform bool uNormalView;
uniform bool uUVView;
void main() {
       if(uNormalView) fragColor = vec4(vNormal, 1);
  else if(uUVView)     fragColor = vec4(vUV, 0, 1);
  
  else fragColor = texture(uAlbedoTex, vUV) * vColor;
}
