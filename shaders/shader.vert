#version 450

layout(set = 0, binding = 0) uniform UniformBufferObject {
	mat4 model;
	mat4 view;
	mat4 proj;
	vec3 cameraPos;
	uint fogStart;
	uint fogEnd;
} ubo;

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec2 inTexCoord;
layout(location = 2) in uint inTexIndex;

layout(location = 0) out vec2 fragTexCoord;
layout(location = 1) flat out uint fragTexIndex;
layout(location = 2) out vec3 fragWorldPos;
layout(location = 3) out vec3 cameraPos;
layout(location = 4) out uint fogStart;
layout(location = 5) out uint fogEnd;

void main() {
	vec4 worldPosition = ubo.model * vec4(inPosition, 1.0);

	gl_Position = ubo.proj * ubo.view * worldPosition;
	fragTexCoord = inTexCoord;
	fragTexIndex = inTexIndex;
	fragWorldPos = worldPosition.xyz;
	cameraPos = ubo.cameraPos;
	fogStart = ubo.fogStart;
	fogEnd = ubo.fogEnd;
}
