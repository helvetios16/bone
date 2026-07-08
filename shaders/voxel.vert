#version 410 core
layout (location = 0) in vec3 aPos;      // vertice local del cubo unitario (-0.5..0.5)
layout (location = 1) in vec3 aNormal;   // normal de la cara del cubo
layout (location = 2) in vec3 aInstancePos; // coordenadas de rejilla (x,y,z) del voxel

out vec3 vNormal;
out vec3 vWorldPos;

uniform mat4 uView;
uniform mat4 uProjection;
uniform vec3 uCenter;
uniform float uVoxelSize;
uniform vec3 uCutMax; // corte por eje: se ocultan voxeles con coord > uCutMax

out float gl_ClipDistance[3];

void main() {
    vec3 worldPos = (aInstancePos - uCenter + aPos) * uVoxelSize;
    vNormal = aNormal;
    vWorldPos = worldPos;

    gl_ClipDistance[0] = uCutMax.x - aInstancePos.x;
    gl_ClipDistance[1] = uCutMax.y - aInstancePos.y;
    gl_ClipDistance[2] = uCutMax.z - aInstancePos.z;

    gl_Position = uProjection * uView * vec4(worldPos, 1.0);
}
