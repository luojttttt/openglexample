#version 330 core
out vec4 FragColor;
in vec3 FragPos;
in vec3 Normal;
in vec4 FragPosLightSpace;

uniform vec3 lightPos;
uniform vec3 lightDir;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform vec3 objectColor;
uniform float metallic;
uniform float roughness;

// 阴影
uniform sampler2D shadowMap;
uniform samplerCube pointShadowMap;
uniform float depthBias;
uniform int lightType;  // 0=方向光, 1=聚光灯, 2=点光源
uniform float farPlane;
uniform int pcfRange;   // PCF 采样范围: 0=无PCF, 1=3x3, 2=5x5, 3=7x7

const float PI = 3.14159265359;

// PBR 工具函数
float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;
    float nom = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;
    return nom / max(denom, 0.0000001);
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

// 方向光/聚光灯阴影计算
float calcDirSpotShadow(vec4 fragPosLightSpace, vec3 normal, vec3 lightDirToLight) {
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;
    if (projCoords.z > 1.0) return 0.0;

    float currentDepth = projCoords.z;

    float shadow = 0.0;

    if (pcfRange == 0) {
        // 无 PCF：单次采样
        float closestDepth = texture(shadowMap, projCoords.xy).r;
        shadow = currentDepth - depthBias > closestDepth ? 1.0 : 0.0;
    } else {
        // PCF：根据 pcfRange 决定采样范围
        vec2 texelSize = 1.0 / vec2(textureSize(shadowMap, 0));
        int range = (pcfRange == 1) ? 1 : ((pcfRange == 2) ? 2 : 3);
        int validSamples = 0;
        for (int x = -range; x <= range; ++x) {
            for (int y = -range; y <= range; ++y) {
                vec2 sampleCoord = projCoords.xy + vec2(x, y) * texelSize;
                // 只计算在 [0,1] 范围内的有效采样点
                if (sampleCoord.x < 0.0 || sampleCoord.x > 1.0 ||
                    sampleCoord.y < 0.0 || sampleCoord.y > 1.0) {
                    continue;
                }
                float pcfDepth = texture(shadowMap, sampleCoord).r;
                shadow += currentDepth - depthBias > pcfDepth ? 1.0 : 0.0;
                validSamples++;
            }
        }
        if (validSamples > 0) shadow /= float(validSamples);
    }

    // 聚光灯切角检查
    if (lightType == 1) {
        float theta = dot(lightDirToLight, normalize(-lightDir));
        float outerCutOff = cos(radians(25.0));
        if (theta < outerCutOff) shadow = 1.0;
    }

    return shadow;
}

// 点光源阴影计算
float calcPointShadow(vec3 fragPos) {
    vec3 fragToLight = fragPos - lightPos;
    float currentDepth = length(fragToLight);

    float bias = depthBias * 10.0;
    float shadow = 0.0;

    if (pcfRange == 0) {
        // 无 PCF
        float closestDepth = texture(pointShadowMap, fragToLight).r;
        closestDepth *= farPlane;
        shadow = currentDepth - bias > closestDepth ? 1.0 : 0.0;
    } else {
        // PCF：在方向向量周围采样
        float offset = 0.05 * float(pcfRange);
        int samples = 0;
        for (float x = -offset; x <= offset; x += offset / float(pcfRange)) {
            for (float y = -offset; y <= offset; y += offset / float(pcfRange)) {
                for (float z = -offset; z <= offset; z += offset / float(pcfRange)) {
                    float closest = texture(pointShadowMap, fragToLight + vec3(x, y, z)).r;
                    closest *= farPlane;
                    if (currentDepth - bias > closest)
                        shadow += 1.0;
                    samples++;
                }
            }
        }
        shadow /= float(samples);
    }

    if (currentDepth > farPlane) shadow = 0.0;

    return shadow;
}

void main() {
    vec3 N = normalize(Normal);
    vec3 V = normalize(viewPos - FragPos);

    vec3 albedo = objectColor;
    float ao = 1.0;

    vec3 F0 = vec3(0.04);
    F0 = mix(F0, albedo, metallic);

    vec3 L;
    vec3 radiance;

    if (lightType == 0) {
        // 方向光
        L = normalize(-lightDir);
        radiance = lightColor;
    } else if (lightType == 1) {
        // 聚光灯
        L = normalize(lightPos - FragPos);
        float dist = length(lightPos - FragPos);
        float attenuation = 1.0 / (1.0 + 0.09 * dist + 0.032 * dist * dist);
        float theta = dot(L, normalize(-lightDir));
        float epsilon = cos(radians(15.0)) - cos(radians(25.0));
        float intensity = clamp((theta - cos(radians(25.0))) / epsilon, 0.0, 1.0);
        radiance = lightColor * attenuation * intensity;
    } else {
        // 点光源（硬边界范围，便于教学观察）
        L = normalize(lightPos - FragPos);
        float dist = length(lightPos - FragPos);
        float radius = 5.0;
        if (dist > radius) {
            radiance = vec3(0.0);
        } else {
            float attenuation = 1.0 - (dist / radius) * (dist / radius);
            radiance = lightColor * attenuation;
        }
    }

    vec3 H = normalize(V + L);

    float NDF = DistributionGGX(N, H, roughness);
    float G = GeometrySmith(N, V, L, roughness);
    vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 numerator = NDF * G * F;
    float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = numerator / denominator;

    vec3 kS = F;
    vec3 kD = vec3(1.0) - kS;
    kD *= (1.0 - metallic);

    float NdotL = max(dot(N, L), 0.0);
    vec3 Lo = (kD * albedo / PI + specular) * radiance * NdotL;

    // 阴影
    float shadow = 0.0;
    if (lightType == 2) {
        shadow = calcPointShadow(FragPos);
    } else {
        shadow = calcDirSpotShadow(FragPosLightSpace, N, L);
    }

    vec3 ambient = vec3(0.15) * albedo * ao;
    vec3 color = ambient + Lo * (1.0 - shadow);

    // 色调映射 + gamma
    color = color / (color + vec3(1.0));
    color = pow(color, vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
