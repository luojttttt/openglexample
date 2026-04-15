#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;

uniform vec3 lightPos;      // 聚光灯位置
uniform vec3 lightDir;      // 聚光灯方向
uniform vec3 viewPos;       // 摄像机位置

uniform vec3 lightColor;    // 光源颜色
uniform vec3 objectColor;   // 物体颜色

// 聚光灯参数
uniform float cutOff;       // 内切角（余弦值）
uniform float outerCutOff;  // 外切角（余弦值）

// 衰减参数
uniform float constant;     // 常数项
uniform float linear;       // 一次项
uniform float quadratic;    // 二次项

void main() {
    // === 环境光 (Ambient) ===
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * lightColor;

    // === 漫反射 (Diffuse) ===
    vec3 norm = normalize(Normal);
    vec3 lightDirToFrag = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDirToFrag), 0.0);
    vec3 diffuse = diff * lightColor;

    // === 镜面反射 (Specular) ===
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDirToFrag, norm);
    float specularStrength = 1.0;
    float shininess = 32.0;
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    vec3 specular = specularStrength * spec * lightColor;

    // === 聚光灯效果 ===
    float theta = dot(lightDirToFrag, normalize(-lightDir));
    float epsilon = cutOff - outerCutOff;
    float intensity = clamp((theta - outerCutOff) / epsilon, 0.0, 1.0);

    diffuse  *= intensity;
    specular *= intensity;

    // === 距离衰减 ===
    float distance = length(lightPos - FragPos);
    float attenuation = 1.0 / (constant + linear * distance + quadratic * (distance * distance));

    ambient  *= attenuation;
    diffuse  *= attenuation;
    specular *= attenuation;

    // === 最终颜色 ===
    vec3 result = (ambient + diffuse + specular) * objectColor;
    FragColor = vec4(result, 1.0);
}
