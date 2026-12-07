#version 450

layout(push_constant) uniform PushConstants {
    mat4 viewProj;   // proj * mat4(mat3(view))
} pc;

layout(location = 0) out vec3 fragDir;

const vec3 corners[8] = vec3[](
    vec3(-1,-1,-1), vec3( 1,-1,-1), vec3( 1, 1,-1), vec3(-1, 1,-1),
    vec3(-1,-1, 1), vec3( 1,-1, 1), vec3( 1, 1, 1), vec3(-1, 1, 1)
);

const int indices[36] = int[](
    0,1,2, 2,3,0,   // -Z
    4,5,6, 6,7,4,   // +Z
    0,4,7, 7,3,0,   // -X
    1,5,6, 6,2,1,   // +X
    3,2,6, 6,7,3,    // +Y
    0,1,5, 5,4,0    // -Y
);

void main() {
    vec3 pos = corners[indices[gl_VertexIndex]];
    fragDir = pos;
    gl_Position = pc.viewProj * vec4(pos, 1.0);
}