#version 410 core
layout (location = 0) in vec3 aPos;      // vertice suavizado y centrado
layout (location = 1) in vec3 aNormal;   // normal suavizada

out vec3 vNormal;
out vec3 vWorldPos;

uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uCenter;
uniform float uVoxelSize;
uniform vec3 uCutMax; // corte por eje: se ocultan voxeles con coord > uCutMax

out float gl_ClipDistance[3];

void main() {
    vec3 worldPos = aPos * uVoxelSize;
    vNormal = aNormal;
    vWorldPos = worldPos;

    // Recuperar coordenada original en la grilla para el plano de corte
    vec3 originalCoord = aPos + uCenter;
    gl_ClipDistance[0] = uCutMax.x - originalCoord.x;
    gl_ClipDistance[1] = uCutMax.y - originalCoord.y;
    gl_ClipDistance[2] = uCutMax.z - originalCoord.z;

    gl_Position = uProjection * uView * vec4(worldPos, 1.0);
}
