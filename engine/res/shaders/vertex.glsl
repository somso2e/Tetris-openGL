#version 330 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aTexCoord;
layout (location = 3) in float aTexIndex;
layout (location = 4) in float aIsText;

uniform mat4 projection;

out vec4 vColor;
out vec2 vTexCoord;
// The same for every vertex of a quad: flat, so they are not interpolated
flat out float vTexIndex;
flat out float vIsText;

void main()
{
	vColor = aColor;
	vTexCoord = aTexCoord;
	vTexIndex = aTexIndex;
	vIsText = aIsText;
	gl_Position = projection * vec4(aPos, 0.0, 1.0);
}
