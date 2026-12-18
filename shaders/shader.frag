#version 450

layout(set = 0, binding = 1) uniform sampler2DArray texSampler;

layout(location = 0) in vec2 fragTexCoord;
layout(location = 1) flat in uint fragTexIndex;
layout(location = 2) in vec3 fragWorldPos;
layout(location = 3) in vec3 cameraPos;
layout(location = 4) in flat uint fogStart;
layout(location = 5) in flat uint fogEnd;

layout(location = 0) out vec4 outColor;

void main() {
	vec4 terrainColor = texture(texSampler, vec3(fragTexCoord, float(fragTexIndex)));
	float distanceToCamera = length(fragWorldPos - cameraPos);
	float fogFactor = clamp((fogEnd - distanceToCamera) / (fogEnd - fogStart), 0., 1.);

	outColor = mix(vec4(0.5, 0.5, 0.5, 1.0), terrainColor, fogFactor);
}
