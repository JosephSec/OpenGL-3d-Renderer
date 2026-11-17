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


void main() {
  fragColor = texture(uAlbedoTex, vUV) * vColor;
}
