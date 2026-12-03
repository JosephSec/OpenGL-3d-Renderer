#version 430 core

in vec2 vUV;

layout (location = 0) out vec4 outColor;


uniform int uRenderMode;
uniform bool uDoPost;

uniform sampler2D uColor;
uniform sampler2D uNormal;
uniform sampler2D uUV;
uniform sampler2D uDepth;


// =====================================================================
//  UNIFORMS
// =====================================================================
uniform vec2 uViewSize;
uniform float uTime;

// =====================================================================
//  SETTINGS
// =====================================================================

// ---- colour pipeline ----
const bool  SCENE_IS_LINEAR = false;  // Set true if your lit shader already writes linear light, so this shader skips its sRGB-to-linear conversion.
const float EXPOSURE        = 1.0;    // Multiplies overall image brightness before tonemapping, where values above 1 are brighter.

// ---- lens / film / grade ----
const float CA_AMOUNT  = 0.0015; // How far the red and blue channels shift apart toward the screen edges (chromatic aberration).
const float VIGNETTE   = 0.3;    // How much the corners of the image darken, where 0 is off.
const float GRAIN      = 0.02;   // The strength of the animated film grain.
const float SATURATION = 1.05;   // The colour intensity of the final image, where 1.0 is unchanged and 0.0 is greyscale.
const float CONTRAST   = 0.15;   // How strongly an S-curve is applied to the final image, where 0 is off.

// =====================================================================
//  CONSTANTS
// =====================================================================
const float PI           = 3.14159265359;
const float GOLDEN_ANGLE = 2.39996323;

ivec2 gSize;
uvec2 gPix;
uint  gFrame;

// =====================================================================
//  HELPERS
// =====================================================================
float luma(vec3 c) { return dot(c, vec3(0.2126, 0.7152, 0.0722)); }
float max3(vec3 c) { return max(c.r, max(c.g, c.b)); }

float ign(vec2 p) { return fract(52.9829189 * fract(dot(p, vec2(0.06711056, 0.00583715)))); }

uint pcg(uint v) {
  uint state = v * 747796405u + 2891336453u;
  uint word  = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
  return (word >> 22u) ^ word;
}
float rnd(uint k) {
  return float(pcg(gPix.x + pcg(gPix.y + pcg(k + gFrame * 7919u)))) * 2.3283064e-10;
}

vec3 srgbToLinear(vec3 c) {
  c = max(c, 0.0);
  return mix(c / 12.92, pow((c + 0.055) / 1.055, vec3(2.4)), step(vec3(0.04045), c));
}
vec3 linearToSrgb(vec3 c) {
  c = max(c, 0.0);
  return mix(c * 12.92, 1.055 * pow(c, vec3(1.0 / 2.4)) - 0.055, step(vec3(0.0031308), c));
}

vec3 sceneColor(vec2 uv) {
  vec3 c = texture(uColor, uv).rgb;
  if (!SCENE_IS_LINEAR) c = srgbToLinear(c);
  return c;
}

// =====================================================================
//  TONEMAP (ACES, Hill fit)
// =====================================================================
const mat3 ACES_IN = mat3(
  0.59719, 0.07600, 0.02840,
  0.35458, 0.90834, 0.13383,
  0.04823, 0.01566, 0.83777);
const mat3 ACES_OUT = mat3(
    1.60475, -0.10208, -0.00327,
  -0.53108,  1.10813, -0.07276,
  -0.07367, -0.00605,  1.07602);

vec3 aces(vec3 c) {
  c = ACES_IN * c;
  vec3 a = c * (c + 0.0245786) - 0.000090537;
  vec3 b = c * (0.983729 * c + 0.4329510) + 0.238081;
  return clamp(ACES_OUT * (a / b), 0.0, 1.0);
}


vec4 getProcessedColor() {
  gSize  = ivec2(uViewSize + 0.5);
  gPix   = uvec2(gl_FragCoord.xy);
  gFrame = uint(floor(uTime * 24.0));

  vec2 fragPx = gl_FragCoord.xy;
  vec3 col    = sceneColor(vUV);

  // ---------- lateral chromatic aberration ----------
  {
    vec2 cc  = vUV - 0.5;
    vec2 off = cc * CA_AMOUNT;
    vec3 c0  = sceneColor(vUV);
    col.r += sceneColor(vUV + off).r - c0.r;
    col.b += sceneColor(vUV - off).b - c0.b;
    col = max(col, 0.0);
  }

  // ---------- natural (cos^4) vignette ----------
  // Note: uProj removed, using simple UV-distance vignette instead.
  {
    vec2 uv = vUV * 2.0 - 1.0;
    float v = 1.0 - dot(uv, uv) * 0.5;
    col *= mix(1.0, v * v, VIGNETTE);
  }

  // ---------- tonemap + grade ----------
  col = aces(col * EXPOSURE / 0.6);
  col = linearToSrgb(col);

  float l = luma(col);
  col = mix(vec3(l), col, SATURATION);
  col = mix(col, smoothstep(0.0, 1.0, col), CONTRAST);
  col *= mix(vec3(0.97, 1.0, 1.03), vec3(1.03, 1.0, 0.97), smoothstep(0.15, 0.85, l));

  // ---------- film grain ----------
  {
    float gt = floor(uTime * 24.0);
    float g1 = ign(fragPx + 13.37 * gt) - 0.5;
    float g2 = ign(fragPx.yx + 7.77 * gt + 91.0) - 0.5;
    float lm = luma(col);
    float gAmt = GRAIN * (0.4 + 0.6 * (1.0 - abs(2.0 * lm - 1.0)));
    col += (g1 + vec3(g2, -g2, g2 * 0.5) * 0.35) * gAmt;
  }

  // ---------- triangular dither ----------
  col += (rnd(30u) - rnd(31u)) / 255.0;

  return vec4(clamp(col, 0.0, 1.0), 1.0);
}

vec4 getColor() {
  switch(uRenderMode) {
    default: //Fallback (uRenderMode Error)
      return vec4(texture(uDepth, vUV).r, 0,0,1.0);
    case 0:  //Default
      return uDoPost? getProcessedColor() : vec4(texture(uColor, vUV).rgb, 1);
    case 1:  //Normal
      return vec4(texture(uNormal, vUV).rgb, 1.0);
    case 2:  //UV
      return vec4(texture(uUV, vUV).rgb, 1.0);
    case 3:  //Depth
      return vec4(texture(uDepth, vUV).rgb, 1.0);
  }

  return vec4(1,0,0,1);
}

void main() {
  outColor = getColor();
}
