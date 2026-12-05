#version 330 core

layout (location = 0) out vec4 oColor;

in vec4 vColor;
in vec2 vTexCoord;
flat in float vTexIndex;
flat in float vIsText;

uniform sampler2D uTextures[32];

// GLSL 3.30 can only index an array of samplers with a constant, so each
// slot needs its own case
#define SAMPLE_CASE(i) case i: return texture(uTextures[i], uv);

vec4 sampleTexture(int index, vec2 uv)
{
	switch (index) {
	SAMPLE_CASE(0)  SAMPLE_CASE(1)  SAMPLE_CASE(2)  SAMPLE_CASE(3)
	SAMPLE_CASE(4)  SAMPLE_CASE(5)  SAMPLE_CASE(6)  SAMPLE_CASE(7)
	SAMPLE_CASE(8)  SAMPLE_CASE(9)  SAMPLE_CASE(10) SAMPLE_CASE(11)
	SAMPLE_CASE(12) SAMPLE_CASE(13) SAMPLE_CASE(14) SAMPLE_CASE(15)
	SAMPLE_CASE(16) SAMPLE_CASE(17) SAMPLE_CASE(18) SAMPLE_CASE(19)
	SAMPLE_CASE(20) SAMPLE_CASE(21) SAMPLE_CASE(22) SAMPLE_CASE(23)
	SAMPLE_CASE(24) SAMPLE_CASE(25) SAMPLE_CASE(26) SAMPLE_CASE(27)
	SAMPLE_CASE(28) SAMPLE_CASE(29) SAMPLE_CASE(30) SAMPLE_CASE(31)
	}
	return vec4(1.0);
}

void main()
{
	vec4 texel = sampleTexture(int(vTexIndex + 0.5), vTexCoord);

	if (vIsText > 0.5) {
		// Glyph atlases only have a red channel, which is the coverage
		oColor = vec4(vColor.rgb, texel.r * vColor.a);
	} else {
		oColor = texel * vColor;
	}
}
