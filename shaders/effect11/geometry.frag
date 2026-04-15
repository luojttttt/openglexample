#version 330 core
layout (location = 0) out vec4 FragColor;    // 场景颜色（HDR），只有一个输出

in vec3 FragPos;
in vec2 TexCoords;
in mat3 TBN;

uniform sampler2D baseColorMap;
uniform sampler2D metallicRoughMap;
uniform sampler2D normalMap;
uniform sampler2D emissiveMap;
uniform int hasNormalMap;
uniform int hasEmissiveMap;

uniform vec3 lightDir;
uniform vec3 lightColor;
uniform vec3 fillLightDir;
uniform vec3 fillLightColor;
uniform vec3 viewPos;
const float PI = 3.14159265359;

float DistributionGGX(vec3 N, vec3 H, float r) {
    float a2 = r*r*r*r;
    float d  = max(dot(N,H),0.0); d = d*d*(a2-1.0)+1.0;
    return a2 / max(PI*d*d, 1e-7);
}
float GeoSmith(float NdotV, float r) {
    float k = (r+1.0)*(r+1.0)/8.0;
    return NdotV / max(NdotV*(1.0-k)+k, 1e-7);
}
vec3 fresnelSchlick(float cosT, vec3 F0) {
    return F0 + (1.0-F0)*pow(clamp(1.0-cosT,0.0,1.0),5.0);
}

vec3 calcLight(vec3 N, vec3 V, vec3 L, vec3 lc, vec3 albedo, float metallic, float roughness, vec3 F0) {
    vec3 H = normalize(V+L);
    float NDF = DistributionGGX(N,H,roughness);
    float G   = GeoSmith(max(dot(N,V),0.0),roughness) * GeoSmith(max(dot(N,L),0.0),roughness);
    vec3  F   = fresnelSchlick(max(dot(H,V),0.0),F0);
    vec3 spec = (NDF*G*F) / max(4.0*max(dot(N,V),0.0)*max(dot(N,L),0.0)+0.0001,1e-7);
    vec3 kD   = (vec3(1.0)-F)*(1.0-metallic);
    return (kD*albedo/PI + spec)*lc*max(dot(N,L),0.0);
}

void main() {
    vec3 albedo    = pow(texture(baseColorMap, TexCoords).rgb, vec3(2.2));
    vec4 mrSample  = texture(metallicRoughMap, TexCoords);
    float metallic  = mrSample.b;
    float roughness = max(mrSample.g, 0.04);

    vec3 N;
    if (hasNormalMap == 1) {
        N = normalize(TBN * (texture(normalMap, TexCoords).rgb * 2.0 - 1.0));
    } else {
        N = normalize(TBN[2]);
    }

    vec3 V  = normalize(viewPos - FragPos);
    vec3 F0 = mix(vec3(0.04), albedo, metallic);

    vec3 Lo = calcLight(N, V, normalize(-lightDir),     lightColor,     albedo, metallic, roughness, F0);
    Lo     += calcLight(N, V, normalize(-fillLightDir), fillLightColor, albedo, metallic, roughness, F0);

    vec3 ambient = vec3(0.55, 0.58, 0.65) * albedo * 1.2;
    vec3 color   = ambient + Lo;

    if (hasEmissiveMap == 1) {
        vec3 emissive = pow(texture(emissiveMap, TexCoords).rgb, vec3(2.2));
        color += emissive * 3.0;  // emissive 在 HDR 中可以大于 1
    }

    FragColor = vec4(color, 1.0);
}
