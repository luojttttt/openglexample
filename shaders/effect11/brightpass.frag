#version 330 core
out vec4 FragColor;
in  vec2 TexCoords;

uniform sampler2D hdrBuffer;      // 完整场景 HDR 纹理（包含背景）
uniform float bloomThreshold;     // 亮度阈值

void main() {
    vec3 color = texture(hdrBuffer, TexCoords).rgb;
    // 每个像素都经过判断，包括背景
    float brightness = dot(color, vec3(0.2126, 0.7152, 0.0722));
    if (brightness > bloomThreshold)
        FragColor = vec4(color, 1.0);
    else
        FragColor = vec4(0.0, 0.0, 0.0, 1.0);
}
