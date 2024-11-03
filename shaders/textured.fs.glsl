#version 330

// From vertex shader
in vec2 texcoord;

// Application data
uniform sampler2D sampler0;
uniform vec3 fcolor;
uniform float opacity;

// Output color
layout(location = 0) out  vec4 color;

void main()
{
	color = vec4(fcolor, opacity) * texture(sampler0, vec2(texcoord.x, texcoord.y));
	//color = vec4(1.0, 0.0, 0.0, 1.0);
}
