#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D image;
uniform vec4 spriteColor;

void main()
{
    vec4 texColor = texture(image, TexCoord);
    FragColor = spriteColor * texColor;
}
