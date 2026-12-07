#!/bin/bash

librairies/VulkanSDK/x86_64/bin/glslc shaders/shader.vert -o shaders/vert.spv
librairies/VulkanSDK/x86_64/bin/glslc shaders/shader.frag -o shaders/frag.spv
librairies/VulkanSDK/x86_64/bin/glslc shaders/skybox.vert -o shaders/skybox_vert.spv
librairies/VulkanSDK/x86_64/bin/glslc shaders/skybox.frag -o shaders/skybox_frag.spv

echo "Shaders compiled successfully!"
