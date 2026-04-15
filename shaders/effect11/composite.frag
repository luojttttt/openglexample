#version 330 core
out vec4 FragColor;
in  vec2 TexCoords;

uniform sampler2D hdrBuffer;   // Pass1 场景颜色（HDR）
uniform sampler2D bloomBlur;   // Pass2 模糊后的 bloom
uniform float exposure;        // 曝光值
uniform float bloomStrength;   // bloom 叠加强度

void main() {
    vec3 hdrColor  = texture(hdrBuffer, TexCoords).rgb;
    vec3 bloomColor = texture(bloomBlur, TexCoords).rgb;

    // 叠加 bloom
    hdrColor += bloomColor * bloomStrength;

    // 曝光 Tone Mapping（比 Reinhard 更可控）
    vec3 mapped = vec3(1.0) - exp(-hdrColor * exposure);

    // Gamma 校正
    mapped = pow(mapped, vec3(1.0 / 2.2));

    FragColor = vec4(mapped, 1.0);
}
