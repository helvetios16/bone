#version 410 core
in vec3 vNormal;
in vec3 vWorldPos;
out vec4 FragColor;

uniform vec3 uViewPos;

uniform vec3 uMaterialAmbient;
uniform vec3 uMaterialDiffuse;
uniform vec3 uMaterialSpecular;
uniform float uMaterialShininess;

uniform vec3 uLight1Pos;
uniform vec3 uLight1Color;
uniform vec3 uLight2Pos;
uniform vec3 uLight2Color;
uniform bool uLight2Enabled;

uniform float uAlpha;

void main() {
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uViewPos - vWorldPos);

    vec3 ambient = uMaterialAmbient * uLight1Color;

    vec3 L1 = normalize(uLight1Pos - vWorldPos);
    float diff1 = max(dot(N, L1), 0.0);
    vec3 diffuse = diff1 * uMaterialDiffuse * uLight1Color;
    vec3 R1 = reflect(-L1, N);
    float spec1 = pow(max(dot(V, R1), 0.0), uMaterialShininess);
    vec3 specular = spec1 * uMaterialSpecular * uLight1Color;

    if (uLight2Enabled) {
        vec3 L2 = normalize(uLight2Pos - vWorldPos);
        float diff2 = max(dot(N, L2), 0.0);
        diffuse += diff2 * uMaterialDiffuse * uLight2Color * 0.5;
        vec3 R2 = reflect(-L2, N);
        float spec2 = pow(max(dot(V, R2), 0.0), uMaterialShininess);
        specular += spec2 * uMaterialSpecular * uLight2Color * 0.5;
    }

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, uAlpha);
}
