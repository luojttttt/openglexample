#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec2 TexCoords;
in mat3 TBN;

// glTF PBR 贴图
uniform sampler2D baseColorMap;      // sRGB, albedo
uniform sampler2D metallicRoughMap;  // linear, G=roughness, B=metallic
uniform sampler2D normalMap;         // linear, tangent-space
uniform sampler2D emissiveMap;       // sRGB, emissive

uniform int hasNormalMap;
uniform int hasEmissiveMap;

uniform vec3 lightDir;      // 主光方向（从光源出发）
uniform vec3 lightColor;
uniform vec3 fillLightDir;  // 补光方向
uniform vec3 fillLightColor;
uniform vec3 viewPos;

const float PI = 3.14159265359;

float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a  = roughness * roughness;
    float a2 = a * a;
    float NdotH2 = max(dot(N, H), 0.0);
    NdotH2 = NdotH2 * NdotH2;
    float denom = NdotH2 * (a2 - 1.0) + 1.0;
    return a2 / max(PI * denom * denom, 1e-7);
}

float GeometrySchlickGGX(float NdotV, float roughness) {
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;
    return NdotV / max(NdotV * (1.0 - k) + k, 1e-7);
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    return GeometrySchlickGGX(max(dot(N, V), 0.0), roughness)
         * GeometrySchlickGGX(max(dot(N, L), 0.0), roughness);
}

vec3 fresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

void main() {
    // --- 采样贴图 ---
    vec3 albedo    = pow(texture(baseColorMap, TexCoords).rgb, vec3(2.2));
    // glTF 规范：G=roughness, B=metallic
    vec4 mrSample   = texture(metallicRoughMap, TexCoords);
    float metallic  = mrSample.b;
    float roughness = max(1.0 - mrSample.g, 0.04);
    // float metallic  = mrSample.g;
    // float roughness = max(mrSample.b, 0.04);
    // float metallic  = 0.8;
    // float roughness = 0.1;

    // --- 法线 ---
    vec3 N;
    if (hasNormalMap == 1) {
        vec3 n = texture(normalMap, TexCoords).rgb * 2.0 - 1.0;
        N = normalize(TBN * n);
    } else {
        N = normalize(TBN[2]);  // TBN 第三列 = 顶点法线
    }

    vec3 V = normalize(viewPos - FragPos);
    vec3 F0 = mix(vec3(0.04), albedo, metallic);

    vec3 Lo = vec3(0.0);

    // --- 主光（方向光）---
    {
        vec3 L = normalize(-lightDir);
        vec3 H = normalize(V + L);
        float NDF = DistributionGGX(N, H, roughness);
        float G   = GeometrySmith(N, V, L, roughness);
        vec3  F   = fresnelSchlick(max(dot(H, V), 0.0), F0);
        vec3 spec = (NDF * G * F) / max(4.0 * max(dot(N,V),0.0) * max(dot(N,L),0.0) + 0.0001, 1e-7);
        vec3 kD = (vec3(1.0) - F) * (1.0 - metallic);
        float NdotL = max(dot(N, L), 0.0);
        Lo += (kD * albedo / PI + spec) * lightColor * NdotL;
    }

    // --- 补光（fill light，来自相反方向，柔和补亮暗面）---
    {
        vec3 L = normalize(-fillLightDir);
        vec3 H = normalize(V + L);
        float NDF = DistributionGGX(N, H, roughness);
        float G   = GeometrySmith(N, V, L, roughness);
        vec3  F   = fresnelSchlick(max(dot(H, V), 0.0), F0);
        vec3 spec = (NDF * G * F) / max(4.0 * max(dot(N,V),0.0) * max(dot(N,L),0.0) + 0.0001, 1e-7);
        vec3 kD = (vec3(1.0) - F) * (1.0 - metallic);
        float NdotL = max(dot(N, L), 0.0);
        Lo += (kD * albedo / PI + spec) * fillLightColor * NdotL;
    }

    // --- 环境光（提高强度，模拟天光漫反射）---
    vec3 ambient = vec3(0.55, 0.58, 0.65) * albedo * 1.2;

    vec3 color = ambient + Lo;

    // --- Emissive ---
    if (hasEmissiveMap == 1) {
        vec3 emissive = pow(texture(emissiveMap, TexCoords).rgb, vec3(2.2));
        color += emissive * 2.0;   // 稍微增强发光
    }

    // --- Tone mapping + Gamma ---
    color = color / (color + vec3(1.0));
    color = pow(color, vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
