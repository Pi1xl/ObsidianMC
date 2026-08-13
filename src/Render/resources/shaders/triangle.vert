#version 460

layout(location = 0) out vec3 vColor;

const vec2 POS[3] = vec2[3](
    vec2( 0.0, -0.6),
    vec2( 0.6,  0.6),
    vec2(-0.6,  0.6)
);

const vec3 COLOR[3] = vec3[3](
    vec3(1.0, 0.0, 0.0), // Red
    vec3(0.0, 1.0, 0.0), // Green
    vec3(0.0, 0.0, 1.0)  // Blue
);

void main() {
    gl_Position = vec4(POS[gl_VertexIndex], 0.0, 1.0);
    vColor = COLOR[gl_VertexIndex];
}
