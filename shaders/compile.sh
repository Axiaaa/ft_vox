#!/bin/bash

librairies/VulkanSDK/x86_64/bin/glslc shaders/shader.vert -o shaders/vert.spv
librairies/VulkanSDK/x86_64/bin/glslc shaders/shader.frag -o shaders/frag.spv

echo "Shaders compiled successfully!"
