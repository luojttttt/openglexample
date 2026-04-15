#version 330 core
in vec3 FragWorldPos;
uniform vec3 lightPos;
uniform float farPlane;
void main() {
    float lightDistance = length(FragWorldPos - lightPos);
    gl_FragDepth = lightDistance / farPlane;
}
