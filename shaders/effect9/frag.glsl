#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in vec4 FragPosLightSpace;

uniform sampler2D diffuseMap;
uniform sampler2D normalMap;
uniform sampler2D specularMap;

uniform vec3 lightPos;
uniform vec3 lightDir;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform float metallic;
uniform float roughness;

uniform sampler2D shadowMap;
uniform float depthBias;
uniform int lightType;
uniform float farPlane;

const float PI = 3.14159265359;

float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    return a2 / max(PI * denom * denom, 0.0000001);
}

float GeometrySchlickGGX(float NdotV, float roughness) {
    float r = (roughness + 1.0);
    float k = (r * r) / 8.0;
    return NdotV / max(NdotV * (1.0 - k) + k, 0.0000001);
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    return GeometrySchlickGGX(max(dot(N, V), 0.0), roughness)
         * GeometrySchlickGGX(max(dot(N, L), 0.0), roughness);
}

vec3 fresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

float calcShadow(vec4 fragPosLightSpace, vec3 normal, vec3 lightDirToLight) {
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;
    if (projCoords.z > 1.0) return 0.0;

    float currentDepth = projCoords.z;
    vec2 texelSize = 1.0 / vec2(textureSize(shadowMap, 0));
    float shadow = 0.0;
    int validSamples = 0;
    for (int x = -1; x <= 1; ++x) {
        for (int y = -1; y <= 1; ++y) {
            vec2 sampleCoord = projCoords.xy + vec2(x, y) * texelSize;
            if (sampleCoord.x < 0.0 || sampleCoord.x > 1.0 ||
                sampleCoord.y < 0.0 || sampleCoord.y > 1.0) continue;
            float pcfDepth = texture(shadowMap, sampleCoord).r;
            shadow += currentDepth - depthBias > pcfDepth ? 1.0 : 0.0;
            validSamples++;
        }
    }
    if (validSamples > 0) shadow /= float(validSamples);
    return shadow;
}

// 是否使用贴图（0=地面等无贴图物体，1=模型）
uniform int useTextures;

void main() {
    // 基础色：有贴图用贴图，无贴图用 uniform
    vec3 albedo;
    float metallicVal;
    float roughnessVal;

    if (useTextures == 1) {
        albedo = pow(texture(diffuseMap, TexCoords).rgb, vec3(2.2));
        // specular 贴图是光泽度（glossiness）：
        //   高值 = 光滑高光区域（金属/光泽）
        //   低值 = 粗糙漫反射区域（皮肤/布料）
        // specular 贴图是 Phong 高光强度图（亮 = 高光强 = 光滑）
        // 不是 PBR Metallic，而是高光强度控制
        float specMap = texture(specularMap, TexCoords).r;
        // 金属度：只有高光极强的区域才视为金属（护甲、金属件）
        metallicVal = pow(specMap, 2.0);  // 用平方使过渡更陡，只有接近1才是金属
        // 粗糙度：高光越强 = 表面越光滑，但保持一定粗糙感
        roughnessVal = mix(0.7, 0.05, specMap);  // 无高光=粗糙0.7，高光最强=光滑0.05
    } else {
        albedo = vec3(0.9, 0.9, 0.9);  // 白色地面
        metallicVal = 0.0;
        roughnessVal = 0.8;
    }

    // 法线贴图（仅模型使用）
    vec3 N = normalize(Normal);
    if (useTextures == 1 && textureSize(normalMap, 0).x > 1) {
        vec3 Q1 = dFdx(FragPos);
        vec3 Q2 = dFdy(FragPos);
        vec2 st1 = dFdx(TexCoords);
        vec2 st2 = dFdy(TexCoords);
        vec3 T = normalize(Q1 * st2.t - Q2 * st1.t);
        vec3 B = normalize(cross(N, T));
        mat3 TBN = mat3(T, B, N);
        vec3 mapNormal = texture(normalMap, TexCoords).rgb;
        mapNormal = mapNormal * 2.0 - 1.0;
        N = normalize(TBN * mapNormal);
    }

    vec3 V = normalize(viewPos - FragPos);
    vec3 L = normalize(-lightDir);
    vec3 H = normalize(V + L);

    vec3 F0 = vec3(0.04);
    F0 = mix(F0, albedo, metallicVal);

    float NDF = DistributionGGX(N, H, roughnessVal);
    float G = GeometrySmith(N, V, L, roughnessVal);
    vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 numerator = NDF * G * F;
    float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = numerator / denominator;

    vec3 kS = F;
    vec3 kD = vec3(1.0) - kS;
    kD *= (1.0 - metallicVal);

    float NdotL = max(dot(N, L), 0.0);
    vec3 Lo = (kD * albedo / PI + specular) * lightColor * NdotL;

    float shadow = calcShadow(FragPosLightSpace, N, L);

    // 带颜色的天空环境光（冷蓝色，模拟天空漫反射）
    vec3 ambientColor = vec3(0.5, 0.55, 0.65);  // 冷蓝偏灰
    vec3 ambient = ambientColor * albedo * 0.35;
    vec3 color = ambient + Lo * (1.0 - shadow);

    // Reinhard 色调映射（防止过曝）
    color = color / (color + vec3(1.0));
    // Gamma 校正
    color = pow(color, vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
