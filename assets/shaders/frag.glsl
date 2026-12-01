#version 460

out vec4 FragColor;

in vec2 out_tex_coord;

uniform sampler2D texture_0;
uniform vec4 color_0;
uniform int texture_included;

void main()
{
	if (texture_included == 1)
		FragColor = texture(texture_0, out_tex_coord) * color_0;
	else
		FragColor = color_0;
}