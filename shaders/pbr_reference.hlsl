// ============================================================
// PBR - Cook-Torrance BRDF (HLSL)
// 方向光版本，用于教学讲解
// ============================================================

#define PI 3.14159265359

// 1. 法线分布函数 (NDF) - Trowbridge-Reitz GGX
//    微面元中，有多少法线方向与半程向量 H 对齐
float NDF_GGX(float3 N, float3 H, float roughness)
{
    float a  = roughness * roughness;
    float a2 = a * a;
    float NdotH  = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;
    float denom  = (NdotH2 * (a2 - 1.0) + 1.0);
    return a2 / max(PI * denom * denom, 0.0001);
}

// 2. 几何函数 - Schlick-GGX + Smith
//    微面元之间的自遮挡程度
float GeometrySchlickGGX(float NdotV, float roughness)
{
    float k = (roughness + 1.0) * (roughness + 1.0) / 8.0;
    return NdotV / max(NdotV * (1.0 - k) + k, 0.0001);
}

float GeometrySmith(float3 N, float3 V, float3 L, float roughness)
{
    return GeometrySchlickGGX(max(dot(N, V), 0.0), roughness)
         * GeometrySchlickGGX(max(dot(N, L), 0.0), roughness);
}

// 3. 菲涅尔方程 - Schlick 近似
//    不同角度下反射光与折射光的比例
float3 FresnelSchlick(float cosTheta, float3 F0)
{
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

// PBR 方向光
float3 PBRDirectionalLight(
    float3 albedo,       // 基础色
    float  metallic,     // 金属度
    float  roughness,    // 粗糙度
    float3 N,            // 法线
    float3 V,            // 视线方向 (片段→相机)
    float3 lightDir,     // 光线方向 (片段→光源)
    float3 lightColor)   // 光源颜色
{
    float3 H = normalize(V + lightDir);  // 半程向量

    // 基础反射率: 电介质0.04, 金属取albedo
    float3 F0 = lerp(float3(0.04, 0.04, 0.04), albedo, metallic);

    // Cook-Torrance 三大组件
    float  NDF = NDF_GGX(N, H, roughness);           // D
    float  G   = GeometrySmith(N, V, lightDir, roughness); // G
    float3 F   = FresnelSchlick(max(dot(H, V), 0.0), F0); // F

    // 镜面反射: (D*G*F) / (4*(N·V)*(N·L))
    float3 spec = NDF * G * F
                / max(4.0 * max(dot(N, V), 0.0) * max(dot(N, lightDir), 0.0) + 0.0001, 0.0001);

    // 能量守恒: kD = (1-F) * (1-metallic)
    float3 kD = (1.0 - F) * (1.0 - metallic);

    // 最终: (kD*albedo/π + specular) * lightColor * (N·L)
    float NdotL = max(dot(N, lightDir), 0.0);
    return (kD * albedo / PI + spec) * lightColor * NdotL;
}

