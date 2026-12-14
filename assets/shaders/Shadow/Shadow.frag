#version 430
in vec3 vWorldPos;

uniform vec3 uLightPos;
uniform float uLightRadius;


void main() {
  float lightDistance = length(vWorldPos - uLightPos);
  gl_FragDepth = lightDistance / uLightRadius;
}